#ifndef IMPACT_MAIN_H
#define IMPACT_MAIN_H

#include "animation.h"
#include "camera.h"
#include "engine.h"
#include "entity.h"
#include "font.h"
#include "input.h"
#include "noise.h"
#include "platform.h"
#include "render.h"
#include "sound.h"
#include "types.h"
#include "utils.h"

typedef enum {
  A_UP,
  A_DOWN,
  A_LEFT,
  A_RIGHT,
  A_JUMP,
  A_SHOOT,
  A_ENTER
} action_t;

// -----------------------------------------------------------------------------
// Global data

typedef struct {
  font_t *font;
  image_t *tileset;
} global_t;

extern global_t g;

// -----------------------------------------------------------------------------
// Scenes

extern scene_t scene_title;
extern scene_t scene_game;

typedef void (*callback_t)(int, void *);

// Accept a struct of callbacks
typedef struct {
  const char *name;
  callback_t on_input;
  callback_t on_update;
  callback_t on_draw;
} Callbacks;

typedef struct {
  int width;
  int height;
  int *data;
  int *colors;
  int *backgrounds;
} DisplayBuffer;

void register_callbacks(Callbacks cb);

void push_callback_fn(const char *name, callback_t input, callback_t update,
                      callback_t draw);
void push_callback(Callbacks cb);
void pop_callback();
void pop_callback_on_key();
void push_wait_callback();

#endif
