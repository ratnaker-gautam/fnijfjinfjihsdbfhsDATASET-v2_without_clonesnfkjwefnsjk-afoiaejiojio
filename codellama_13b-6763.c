//Code Llama-13B DATASET v1.0 Category: Space Invaders Game Clone ; Style: irregular
// Space Invaders Game Clone

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 30
#define MAX_INVADERS 10

typedef struct {
  int x;
  int y;
  int width;
  int height;
  int speed;
} Invader;

Invader invaders[MAX_INVADERS];

void initInvaders() {
  for (int i = 0; i < MAX_INVADERS; i++) {
    invaders[i].x = i * 10;
    invaders[i].y = 0;
    invaders[i].width = 10;
    invaders[i].height = 10;
    invaders[i].speed = 1 + rand() % 3;
  }
}

void drawInvader(int x, int y) {
  printf("%c", '*');
}

void drawInvaders() {
  for (int i = 0; i < MAX_INVADERS; i++) {
    drawInvader(invaders[i].x, invaders[i].y);
  }
}

void updateInvaders() {
  for (int i = 0; i < MAX_INVADERS; i++) {
    invaders[i].y += invaders[i].speed;
    if (invaders[i].y > HEIGHT - invaders[i].height) {
      invaders[i].y = 0;
    }
  }
}

int main() {
  srand(time(NULL));
  initInvaders();
  while (1) {
    drawInvaders();
    updateInvaders();
  }
  return 0;
}