//Gemma-7B DATASET v1.0 Category: Weather simulation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CLOUDS 100

typedef struct Cloud {
  int x, y;
  float size;
  char type;
} Cloud;

Cloud clouds[MAX_CLOUDS];

void initializeClouds() {
  for (int i = 0; i < MAX_CLOUDS; i++) {
    clouds[i].x = rand() % 1000;
    clouds[i].y = rand() % 600;
    clouds[i].size = rand() % 10 + 1;
    clouds[i].type = 'A' + rand() % 3;
  }
}

void drawClouds() {
  for (int i = 0; i < MAX_CLOUDS; i++) {
    switch (clouds[i].type) {
      case 'A':
        printf("o ");
        break;
      case 'B':
        printf("O ");
        break;
      case 'C':
        printf("X ");
        break;
    }
  }
  printf("\n");
}

int main() {
  initializeClouds();
  drawClouds();

  time_t t = time(NULL);
  int dt = 1;
  while (time(NULL) - t < 60) {
    for (int i = 0; i < MAX_CLOUDS; i++) {
      clouds[i].x += rand() % 5 - 2;
      clouds[i].y -= rand() % 3 - 1;
    }
    drawClouds();
    t += dt;
    sleep(dt);
  }

  return 0;
}