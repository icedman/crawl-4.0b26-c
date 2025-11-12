#include "impact.h"

#define CW 5
#define CH 6

#define TW 20 
#define TH 20

global_t g;

static Callbacks cb_stack[32];
static int cb_stack_index = 0;

static Callbacks cb;

void register_callbacks(Callbacks _cb) {
	memcpy(&cb, &_cb, sizeof(Callbacks));
}

static void update(void) {
  if (!cb.on_input) return;
	if (input_pressed(A_LEFT)) {
		cb.on_input(A_LEFT, NULL);
	}
	if (input_pressed(A_RIGHT)) {
		cb.on_input(A_RIGHT, NULL);
	}
  if (input_pressed(A_UP)) {
    cb.on_input(A_UP, NULL);
  }
  if (input_pressed(A_DOWN)) {
    cb.on_input(A_DOWN, NULL);
  }
  if (input_pressed(A_JUMP)) {
    cb.on_input(A_JUMP, NULL);
  }
  if (input_pressed(A_SHOOT)) {
    cb.on_input(A_SHOOT, NULL);
  }
}

static void draw(void) {
  // render_clear(0);

  if (!g.font) return;

  if (!cb.on_draw) {
    font_draw(g.font, vec2(200, 120), "callbacks not set", FONT_ALIGN_CENTER);
    return;
  }
  DisplayBuffer db;

  render_push();  
  // render_scale(vec2(2.0, 2.0));

  cb.on_draw(0, &db);

  for(int y=0; y<db.height; y++) {
    int *p = db.data;
    p += (y * db.width);
    for(int x=0; x<db.height; x++) {
      int c = *p++;
      if (c == 0) continue;
      char tmp[2];
      sprintf(tmp, "%c", c);
      font_draw(g.font, vec2(CW * x, CH * y), tmp, FONT_ALIGN_CENTER);
    }
  }

  vec2i_t tile_size = { .x = TW, .y = TH };
  for(int y=0; y<40; y++) {
    int *p = db.data;
    p += (y * db.width);
    for(int x=0; x<40; x++) {
      int c = *p++;
      // if (c == 0) continue;
      int tile = 80 + x;
      vec2_t pos = { .x = x * TW - 20 * TW, .y = y * TH - 8 * TH };
      image_draw_tile(g.tileset, tile, tile_size, pos);
    }
  }

  render_pop();
}

scene_t scene_game = {.update = update, .draw = draw };
entity_vtab_t entity_vtab_other = {};

#ifdef PLATFORM_PLAYDATE
void on_init();
#endif

void main_init(void) {
  #ifdef PLATFORM_PLAYDATE
  on_init();
  #endif

  // Gamepad
  input_bind(INPUT_GAMEPAD_DPAD_LEFT, A_LEFT);
  input_bind(INPUT_GAMEPAD_DPAD_RIGHT, A_RIGHT);
  input_bind(INPUT_GAMEPAD_L_STICK_LEFT, A_LEFT);
  input_bind(INPUT_GAMEPAD_L_STICK_RIGHT, A_RIGHT);
  input_bind(INPUT_GAMEPAD_B, A_SHOOT);
  input_bind(INPUT_GAMEPAD_A, A_JUMP);

  // Keyboard
  input_bind(INPUT_KEY_D, A_ENTER);
  input_bind(INPUT_KEY_LEFT, A_LEFT);
  input_bind(INPUT_KEY_RIGHT, A_RIGHT);
  input_bind(INPUT_KEY_UP, A_UP);
  input_bind(INPUT_KEY_DOWN, A_DOWN);
  input_bind(INPUT_KEY_A, A_SHOOT);
  input_bind(INPUT_KEY_S, A_JUMP);

  g.font = font("assets/font_04b03.qoi", "assets/font_04b03.json");
  g.tileset = image("assets/Scroll-o-Sprites.qoi");

  engine_set_scene(&scene_game);
}

void main_cleanup(void) {
  printf("cleanup\n");
  images_free();
}
