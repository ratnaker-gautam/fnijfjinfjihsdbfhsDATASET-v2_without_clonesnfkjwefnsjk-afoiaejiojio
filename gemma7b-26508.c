//Gemma-7B DATASET v1.0 Category: Weather simulation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CLOUDS 20
#define MAX_RAIN 10

typedef struct Cloud {
  int x, y, size, moisture;
} Cloud;

Cloud clouds[MAX_CLOUDS];

void initializeClouds() {
  for (int i = 0; i < MAX_CLOUDS; i++) {
    clouds[i].x = rand() % 1000;
    clouds[i].y = rand() % 1000;
    clouds[i].size = rand() % 10;
    clouds[i].moisture = rand() % MAX_RAIN;
  }
}

void drawClouds() {
  for (int i = 0; i < MAX_CLOUDS; i++) {
    printf("(");
    printf("%d, %d), ", clouds[i].x, clouds[i].y);
    printf("size: %d, moisture: %d)\n", clouds[i].size, clouds[i].moisture);
  }
}

void simulateWeather() {
  initializeClouds();
  drawClouds();

  time_t t = time(NULL);
  for (int i = 0; i < 10; i++) {
    for (int j = 0; j < MAX_CLOUDS; j++) {
      clouds[j].moisture--;
      if (clouds[j].moisture <= 0) {
        clouds[j].moisture = rand() % MAX_RAIN;
      }
    }

    drawClouds();

    sleep(1);
  }
}

int main() {
  simulateWeather();

  return 0;
}