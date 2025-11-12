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
	_cb.name = "";
	memcpy(&cb, &_cb, sizeof(Callbacks));
}

void push_callback_fn(const char *name, callback_t input, callback_t update, callback_t draw) {
	Callbacks cb;
	cb.name = name;
	cb.on_input = input;
	cb.on_update = update;
	cb.on_draw = draw;
	push_callback(cb);
}

void push_callback(Callbacks _cb) {
	memcpy(&cb_stack[cb_stack_index++], &_cb, sizeof(Callbacks));
}

void pop_callback() {
	cb_stack_index--;
}

void wait_for_key(int k, void*) {
	if (k > 0) {
		pop_callback();
	}
}

void pop_callback_on_key() {
	if (cb_stack_index > 0) {
		Callbacks *cb = &cb_stack[cb_stack_index-1];
		cb->on_input = wait_for_key;
	}
}

void push_wait_callback() {
	Callbacks cb;
	cb.name = "wait";
	cb.on_input = wait_for_key;
	cb.on_update = NULL;
	cb.on_draw = NULL;
	push_callback(cb);
}

static void update(void) {
	callback_t on_input = NULL;
	callback_t on_update = NULL;
	if (cb_stack_index > 0) {
		on_input = cb_stack[cb_stack_index-1].on_input;
		on_update = cb_stack[cb_stack_index-1].on_update;
		printf("%s\n", cb_stack[cb_stack_index-1].name);
	}
	if (!on_input) {
		on_input = cb.on_input;
	}
	if (!on_update) {
		on_update = cb.on_update;
	}
	
	if (on_update) {
		on_update(0, NULL);
	}

	if (on_input) { 
	if (input_pressed(A_LEFT)) {
		return on_input(A_LEFT, NULL);
	}
	if (input_pressed(A_RIGHT)) {
		return on_input(A_RIGHT, NULL);
	}
  if (input_pressed(A_UP)) {
    return on_input(A_UP, NULL);
  }
  if (input_pressed(A_DOWN)) {
    return on_input(A_DOWN, NULL);
  }
  if (input_pressed(A_JUMP)) {
    return on_input(A_JUMP, NULL);
  }
  if (input_pressed(A_SHOOT)) {
    return on_input(A_SHOOT, NULL);
  }
	}
}

static void draw(void) {
  render_clear(0);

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
      font_draw(g.font, vec2(4 + CW * x, 4 + CH * y), tmp, FONT_ALIGN_CENTER);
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
