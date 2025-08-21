//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#define bool int
#define true 1
#define false 0
typedef struct car {
  int x, y;
  bool moving;
  char dir;
} car;
typedef struct road {
  int start, end;
  bool dir;
} road;
car cars[1000];
road roads[1000];
int num_cars, num_roads;
void init() {
  num_cars = 0;
  num_roads = 0;
  for (int i = 0; i < 1000; i++) {
    cars[i].x = 0;
    cars[i].y = 0;
    cars[i].moving = false;
    cars[i].dir = 'N';
    roads[i].start = 0;
    roads[i].end = 0;
    roads[i].dir = false;
  }
}
void add_car() {
  if (num_cars < 1000) num_cars++;
  cars[num_cars - 1].x = rand() % 100;
  cars[num_cars - 1].y = rand() % 100;
  cars[num_cars - 1].moving = true;
  cars[num_cars - 1].dir = rand() % 4 == 0 ? 'N' : rand() % 4 == 1 ? 'E' : rand() % 4 == 2 ? 'S' : 'W';
}
void add_road() {
  if (num_roads < 1000) num_roads++;
  roads[num_roads - 1].start = rand() % 100;
  roads[num_roads - 1].end = rand() % 100;
  roads[num_roads - 1].dir = rand() % 2 == 0 ? false : true;
}
void move_cars() {
  for (int i = 0; i < num_cars; i++) {
    if (!cars[i].moving) continue;
    if (cars[i].dir == 'N') cars[i].y--;
    if (cars[i].dir == 'E') cars[i].x++;
    if (cars[i].dir == 'S') cars[i].y++;
    if (cars[i].dir == 'W') cars[i].x--;
    if (cars[i].x < 0) cars[i].x = 99;
    if (cars[i].y < 0) cars[i].y = 99;
    if (cars[i].x > 99) cars[i].x = 0;
    if (cars[i].y > 99) cars[i].y = 0;
  }
}
void draw_cars() {
  for (int i = 0; i < num_cars; i++) {
    printf("%c", '0' + cars[i].dir);
  }
}
void draw_roads() {
  for (int i = 0; i < num_roads; i++) {
    if (roads[i].dir) {
      for (int j = roads[i].start; j <= roads[i].end; j++) {
        printf("-");
      }
    } else {
      for (int j = roads[i].start; j <= roads[i].end; j++) {
        printf("|");
      }
    }
  }
}
int main() {
  init();
  int time = 0;
  while (true) {
    draw_cars();
    draw_roads();
    move_cars();
    time++;
    usleep(10000);
    system("clear");
  }
  return 0;
}