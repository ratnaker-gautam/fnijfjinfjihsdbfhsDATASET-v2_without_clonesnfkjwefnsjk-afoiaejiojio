//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Weather data structures
typedef struct Cloud {
  int x, y;
  int size;
  float speed;
} Cloud;

typedef struct Rain {
  int x, y;
  int intensity;
  float speed;
} Rain;

typedef struct Snow {
  int x, y;
  int intensity;
  float speed;
} Snow;

// Weather simulation functions
void createClouds(int numClouds, Cloud clouds[]) {
  srand(time(NULL));
  for (int i = 0; i < numClouds; i++) {
    clouds[i].size = 1 + rand() % 10;
    clouds[i].speed = 0.1 + (rand() % 10) * 0.1;
    clouds[i].x = rand() % 100;
    clouds[i].y = rand() % 100;
  }
}

void moveClouds(Cloud clouds[], int numClouds) {
  for (int i = 0; i < numClouds; i++) {
    clouds[i].x += clouds[i].speed;
    if (clouds[i].x > 100) {
      clouds[i].x = 0;
    }
  }
}

void createRain(int numRain, Rain rain[]) {
  srand(time(NULL));
  for (int i = 0; i < numRain; i++) {
    rain[i].intensity = 1 + rand() % 10;
    rain[i].speed = 0.1 + (rand() % 10) * 0.1;
    rain[i].x = rand() % 100;
    rain[i].y = rand() % 100;
  }
}

void moveRain(Rain rain[], int numRain) {
  for (int i = 0; i < numRain; i++) {
    rain[i].y += rain[i].speed;
    if (rain[i].y > 100) {
      rain[i].y = 0;
    }
  }
}

void createSnow(int numSnow, Snow snow[]) {
  srand(time(NULL));
  for (int i = 0; i < numSnow; i++) {
    snow[i].intensity = 1 + rand() % 10;
    snow[i].speed = 0.1 + (rand() % 10) * 0.1;
    snow[i].x = rand() % 100;
    snow[i].y = rand() % 100;
  }
}

void moveSnow(Snow snow[], int numSnow) {
  for (int i = 0; i < numSnow; i++) {
    snow[i].y += snow[i].speed;
    if (snow[i].y > 100) {
      snow[i].y = 0;
    }
  }
}

// Main simulation loop
int main() {
  // Initialize weather data
  int numClouds = 10;
  Cloud clouds[numClouds];
  createClouds(numClouds, clouds);

  int numRain = 5;
  Rain rain[numRain];
  createRain(numRain, rain);

  int numSnow = 5;
  Snow snow[numSnow];
  createSnow(numSnow, snow);

  // Simulate weather
  for (int i = 0; i < 100; i++) {
    // Move weather objects
    moveClouds(clouds, numClouds);
    moveRain(rain, numRain);
    moveSnow(snow, numSnow);

    // Display weather
    printf("Clouds:\n");
    for (int j = 0; j < numClouds; j++) {
      printf("  Cloud %d: (%d, %d), size %d, speed %f\n", j, clouds[j].x, clouds[j].y, clouds[j].size, clouds[j].speed);
    }

    printf("Rain:\n");
    for (int j = 0; j < numRain; j++) {
      printf("  Rain %d: (%d, %d), intensity %d, speed %f\n", j, rain[j].x, rain[j].y, rain[j].intensity, rain[j].speed);
    }

    printf("Snow:\n");
    for (int j = 0; j < numSnow; j++) {
      printf("  Snow %d: (%d, %d), intensity %d, speed %f\n", j, snow[j].x, snow[j].y, snow[j].intensity, snow[j].speed);
    }
  }

  return 0;
}