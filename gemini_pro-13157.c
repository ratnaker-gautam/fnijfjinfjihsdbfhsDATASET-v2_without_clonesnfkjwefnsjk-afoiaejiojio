//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: minimalist
#include <stdarg.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 64
#define HEIGHT 36
#define PIXEL_WIDTH 5

typedef uint8_t u8;

typedef struct {
  bool on;
  u8 color;
} pixel_t;

typedef struct {
  pixel_t pixels[WIDTH][HEIGHT];
} screen_t;

void screen_clear(screen_t *screen) {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      screen->pixels[x][y].on = false;
      screen->pixels[x][y].color = 0;
    }
  }
}

void screen_set_pixel(screen_t *screen, int x, int y, bool on, u8 color) {
  if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
    screen->pixels[x][y].on = on;
    screen->pixels[x][y].color = color;
  }
}

void screen_render(screen_t *screen) {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      for (int i = 0; i < PIXEL_WIDTH; i++) {
        for (int j = 0; j < PIXEL_WIDTH; j++) {
          printf("%c", screen->pixels[x][y].on ? "#" : " ");
        }
      }
    }
    printf("\n");
  }
}

int main(void) {
  screen_t screen;
  screen_clear(&screen);
  screen_set_pixel(&screen, 32, 18, true, 1);
  screen_render(&screen);
  return 0;
}