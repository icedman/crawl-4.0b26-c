#include "liblinux.h"

#ifdef IMPACT_ENGINE

#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#include "impact.h"

const char *argv[] = {"crawl"};

int rogue_main(int argc, char *argv[]);
void rogue_input();

#define DCOLS 90 // 80
#define DROWS 68 // 48

static int wx = 0;
static int wy = 0;

static int displayBuffer[DROWS][DCOLS];
static int colorBuffer[DROWS][DCOLS];
static int bgBuffer[DROWS][DCOLS];
static int current_color = 0;
static int current_bg = 0;

#define MAX_INPUT_CHARS 32
static int inputBuffer[MAX_INPUT_CHARS] = {0};
static int inputIdx = 0;

static char buffer[2048];

int character_set = 1;

int getstr(char *) { return 0; }

int getch(void) {
  if (inputIdx > 0) {
    int c = inputBuffer[0];
    memmove(inputBuffer, inputBuffer + 1,
            inputIdx); // include the null terminator
    inputIdx--;
    return c;
  }
  return 0;
}

char *strlwr(char *str) {
  unsigned int i;
  // for (i = 0; i < strlen(str); i++)
  //     str[i] = tolower(str[i]);

  return (str);
}

char getche(void) {
  printf("getche\n");
  return ' ';
}

int clrscr(void) {
  memset(displayBuffer, 0, sizeof(int) * DROWS * DCOLS);
  memset(colorBuffer, 0, sizeof(int) * DROWS * DCOLS);
  memset(bgBuffer, 0, sizeof(int) * DROWS * DCOLS);
  // printf("\033[2J\033[H");
  return 0;
}

int gotoxy(int x, int y) {
  if (x >= DCOLS)
    x = DCOLS - 1;
  if (y >= DROWS)
    y = DROWS - 1;
  wx = x;
  wy = y;
  return 0;
}

int Itoa(int value, char *strptr, int radix) {
  unsigned int bitmask = 32768;
  int ctr = 0;
  int startflag = 0;

  if (radix == 10) {
    sprintf(strptr, "%i", value);
  }
  if (radix == 2) /* int to "binary string" */
  {
    while (bitmask) {
      if (value & bitmask) {
        startflag = 1;
        sprintf(strptr + ctr, "1");
      } else {
        if (startflag)
          sprintf(strptr + ctr, "0");
      }

      bitmask = bitmask >> 1;
      if (startflag)
        ctr++;
    }

    if (!startflag) /* Special case if value == 0 */
      sprintf((strptr + ctr++), "0");

    strptr[ctr] = (char)NULL;
  }
  return 1; // (OK);                /* Me? Fail? Nah. */
}

int kbhit(void) { return inputIdx > 0; }

int key_to_command(int k) { return k; }

int putch(unsigned char chr) {
  if (wx >= DCOLS || wy >= DROWS) {
    return chr;
  }
  colorBuffer[wy][wx] = current_color;
  bgBuffer[wy][wx] = current_bg;
  displayBuffer[wy][wx++] = chr;
  return chr;
}

int cprintf(const char *format, ...) {
  int i;
  // char buffer[2048];          // One full screen if no control seq...

  va_list argp;

  va_start(argp, format);
  vsprintf(buffer, format, argp);
  va_end(argp);

  int l = strlen(buffer);
  for (int i = 0; i < l; i++) {
    putch(buffer[i]);
  }

  // printf("%s\n", buffer);
  return l;
}

int stricmp(const char *str1, const char *str2) { return 0; }
int translate_keypad(int keyin) { return 0; }

int wherex(void) { return wx; }
int wherey(void) { return wy; }

int window(int x1, int y1, int x2, int y2) { return 0; }

void update_screen(void) {}

void clear_to_end_of_line(void) {
  int *p = (int *)displayBuffer;
  p += (wy * DCOLS);
  memset(p, 0, sizeof(int) * DCOLS);
}

void clear_to_end_of_screen(void) {
  wx = 0;
  while (wy < DROWS) {
    clear_to_end_of_line();
    wy++;
  }
}

int get_number_of_lines_from_curses(void) { return DROWS; }

void get_input_line_from_curses(char *const buff, int len) {
  strcpy(buff, "You");
}

void _setcursortype(int curstype) {}
void delay(unsigned long time) {}
void init_key_to_command() {}
void lincurses_shutdown(void) {}
void lincurses_startup(void) {}
void textbackground(int bg) {
  current_bg = bg;
}
void textcolor(int col) {
  current_color = col;
}

static int push_ch(int c) {
  if (inputIdx + 1 < MAX_INPUT_CHARS) {
    inputBuffer[inputIdx++] = c;
    inputBuffer[inputIdx] = 0;
    printf("%d %c\n", c, c);
    return c;
  }
  return 0;
}

void on_input(int i, void *data) {
  // printf("%d\n", i);
  switch (i) {
  case A_UP:
    push_ch('k');
    break;
  case A_DOWN:
    push_ch('j');
    break;
  case A_LEFT:
    push_ch('h');
    break;
  case A_RIGHT:
    push_ch('l');
    break;
  case A_SHOOT:
    push_ch('\x1b'); // escape
    break;
  case A_JUMP:
    push_ch(' ');
    break;
  default:
    break;
  }
  struct prompt_item *p = get_prompt();
  if (p) {
    printf("prompt: %s\n", p->name);
    p->on_input(p);
    return;
  }
  rogue_input();
}

void on_draw(int i, void *data) {
  DisplayBuffer *db = (DisplayBuffer *)data;
  db->width = DCOLS;
  db->height = DROWS;
  db->data = (int *)displayBuffer;
  db->colors = (int *)colorBuffer;
  db->backgrounds = (int *)bgBuffer;
}

void on_init() {
  Callbacks cb = {
      .on_input = on_input,
      .on_draw = on_draw,
  };
  register_callbacks(cb);

  rogue_main(1, (char **)argv);
}

#ifdef PLATFORM_PLAYDATE
int getuid() { return 0; }
void chmod(char *charFile, int mod) {}
#endif

#ifndef PLATFORM_PLAYDATE
int impact_main(int argc, char *argv[]);
int main(int argc, char *argv[]) {
  on_init();
  return impact_main(argc, argv);
}
#endif

#endif
