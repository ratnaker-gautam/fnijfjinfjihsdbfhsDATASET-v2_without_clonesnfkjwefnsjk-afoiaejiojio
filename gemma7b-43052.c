//Gemma-7B DATASET v1.0 Category: Weather simulation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CLOUDS 100

typedef struct Cloud {
  char name[20];
  int x, y;
  int size;
  float r, g, b;
} Cloud;

Cloud clouds[MAX_CLOUDS];

void initializeClouds(void) {
  for (int i = 0; i < MAX_CLOUDS; i++) {
    clouds[i].name[0] = '\0';
    clouds[i].x = -1;
    clouds[i].y = -1;
    clouds[i].size = 0;
    clouds[i].r = 0.0f;
    clouds[i].g = 0.0f;
    clouds[i].b = 0.0f;
  }
}

void updateClouds(void) {
  for (int i = 0; i < MAX_CLOUDS; i++) {
    if (clouds[i].x == -1) {
      clouds[i].x = rand() % 1000;
      clouds[i].y = rand() % 500;
      clouds[i].size = rand() % 10;
      clouds[i].r = (float)rand() / RAND_MAX;
      clouds[i].g = (float)rand() / RAND_MAX;
      clouds[i].b = (float)rand() / RAND_MAX;
    } else {
      clouds[i].x += rand() % 5 - 2;
      clouds[i].y += rand() % 3 - 1;
    }
  }
}

void drawClouds(void) {
  for (int i = 0; i < MAX_CLOUDS; i++) {
    if (clouds[i].name[0] != '\0') {
      printf("%s at (%d, %d) with size %d\n", clouds[i].name, clouds[i].x, clouds[i].y, clouds[i].size);
    }
  }
}

int main(void) {
  initializeClouds();
  updateClouds();
  drawClouds();

  return 0;
}