#include "engine.h"
#include "platform.h"

#include "pd_api.h"

#define WIDTH 400
#define HEIGHT 240
static uint32_t platform_output_samplerate = 44100;

const char *systemFontPath = "/System/Fonts/Asheville-Sans-14-Bold.pft";
LCDFont *systemFont = NULL;

PlaydateAPI *playdate = NULL;

static float crankClockWise = 0;
static float crankCounterClockWise = 0;

static int platform_update(void *userdata) {
  PlaydateAPI *pd = playdate;

  // platform_pump_events();
  PDButtons current;
  pd->system->getButtonState(&current, NULL, NULL);

  input_set_button_state(INPUT_KEY_LEFT, current & kButtonLeft);
  input_set_button_state(INPUT_KEY_RIGHT, current & kButtonRight);
  input_set_button_state(INPUT_KEY_UP, current & kButtonUp);
  input_set_button_state(INPUT_KEY_DOWN, current & kButtonDown);
  input_set_button_state(INPUT_GAMEPAD_A, current & kButtonA);
  input_set_button_state(INPUT_GAMEPAD_B, current & kButtonB);

  bool crankup = false;
  bool crankdown = false;
  float angleThreshold = 60;
  if (!pd->system->isCrankDocked()) {
    float change = pd->system->getCrankChange();
    if (change != 0) {
      if (change > 0) {
        crankClockWise += change;
        crankCounterClockWise -= engine.tick;
        if (crankClockWise > angleThreshold) {
          // printf("crankUp %f\n", change);
          crankClockWise -= angleThreshold;
          crankup = true;
        }
      } else if (change < 0) {
        crankCounterClockWise += abs(change);
        crankClockWise -= engine.tick;
        if (crankCounterClockWise > angleThreshold) {
          // printf("crankDown\n");
          crankCounterClockWise -= angleThreshold;
          crankdown = true;
        }
      } else {
        crankClockWise -= engine.tick;
        crankCounterClockWise -= engine.tick;
      }
      if (crankClockWise < 0) {
        crankClockWise = 0;
      }
      if (crankCounterClockWise < 0) {
        crankCounterClockWise = 0;
      }
    }
    // game.crankPreviousValue = pd->system->getCrankAngle();
  }

  input_set_button_state(INPUT_KEY_Q, crankup);
  input_set_button_state(INPUT_KEY_W, crankdown);

  platform_prepare_frame();
  engine_update();
  platform_end_frame();

  return 1;
}

int eventHandler(PlaydateAPI *pd, PDSystemEvent event, uint32_t arg) {
  (void)arg; // arg is currently only used for event = kEventKeyPressed

  if (event == kEventInit) {
    playdate = pd;

    const char *err;
    systemFont = pd->graphics->loadFont(systemFontPath, &err);
    if (systemFont == NULL)
      pd->system->error("%s:%i Couldn't load font %s: %s", __FILE__, __LINE__,
                        systemFontPath, err);

    // Note: If you set an update callback in the kEventInit handler, the system
    // assumes the game is pure C and doesn't run any Lua code in the game

    engine_init();
    pd->system->setUpdateCallback(platform_update, pd);
  }

  return 0;
}

// Return the current time in seconds since program start
double platform_now(void) {
  return (double)playdate->system->getCurrentTimeMilliseconds() / 1000;
}

vec2i_t platform_screen_size() {
  vec2i_t screen_size = vec2i(400, 240);
  return screen_size;
}

void platform_prepare_frame(void) {
  // nothing
}

void platform_end_frame(void) {
  PlaydateAPI *pd = playdate;
  // pd->system->drawFPS(0, 0);
}

// Load a file into temp memory. Must be freed via temp_free()
uint8_t *platform_load_asset(const char *name, uint32_t *bytes_read) {
  PlaydateAPI *pd = playdate;
  SDFile *fp = pd->file->open(name, kFileRead);
  if (!fp) {
    printf("%s\n", pd->file->geterr());
    return NULL;
  }

  pd->file->seek(fp, 0, SEEK_END);
  unsigned int size = pd->file->tell(fp);
  pd->file->seek(fp, 0, SEEK_SET);

  uint8_t *data = malloc(size);
  *bytes_read = pd->file->read(fp, data, size);
  pd->file->close(fp);
  return data;
}

uint32_t platform_samplerate(void) { return platform_output_samplerate; }

void exit(int) {}
void abort(void) {}
void _open_r(void) {}
void _close(void) {}
void _read(void) {}
void _write(void) {}
void _fstat(void) {}
void _lseek_r(void) {}
void _isatty(void) {}
void _link(void) {}
void _unlink(void) {}
void _gettimeofday(void) {}
void __exidx_start(void) {}
void __exidx_end(void) {}

void _kill(void) {}

#ifdef PLATFORM_PLAYDATE

#include "pd_api.h"
extern PlaydateAPI *playdate;

// #define FILE SDFile
// #define fopen(name, mode)                                                      \
//   (playdate->file->open(name, (mode[0] == 'w' ? kFileWrite : kFileReadData)))
// #define fclose(File) playdate->file->close(File)
// #define fread(buf, len, cz, File) playdate->file->read(File, buf, (len * cz))
// #define fwrite(buf, len, cz, File) playdate->file->write(File, buf, (len * cz))
// #define ftell(File) (playdate->file->tell(File))
// #define fseek(File, pos, whence) playdate->file->seek(File, pos, whence)
// #define fgets(buf, len, File) _readLineFileFunction(File, buf, len)

char *_readLineFileFunction(void *fp, void *buf, unsigned int len) {
  PlaydateAPI *pd = playdate;
  if (!fp) {
    return 0;
  }

  char *buffer = (char *)buf;
  int idx = 0;

  char c;
  while (pd->file->read(fp, &c, 1) == 1) { // Read one byte (char) at a time
    if (c == '\n' || c == '\r') {          // Stop at newline or carriage return
      buffer[idx++] = 0;
      break;
    }
    buffer[idx++] = c;
    if (idx == len)
      break;
  }

  if (idx == 0)
    return NULL;

  buffer[idx] = 0;
  return buf;
}
#endif