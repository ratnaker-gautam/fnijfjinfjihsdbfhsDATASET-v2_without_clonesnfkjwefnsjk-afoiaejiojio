//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#define ROBOT_WIDTH  100
#define ROBOT_HEIGHT 100

#define ROBOT_SPEED  10

typedef struct robot_s {
  int16_t x;
  int16_t y;
  int16_t angle;
} robot_t;

void robot_init(robot_t *robot) {
  robot->x = ROBOT_WIDTH / 2;
  robot->y = ROBOT_HEIGHT / 2;
  robot->angle = 0;
}

void robot_move_forward(robot_t *robot) {
  robot->x += ROBOT_SPEED * cos(robot->angle);
  robot->y += ROBOT_SPEED * sin(robot->angle);
}

void robot_turn_left(robot_t *robot) {
  robot->angle -= 10;
}

void robot_turn_right(robot_t *robot) {
  robot->angle += 10;
}

void robot_draw(robot_t *robot) {
  int16_t x0 = robot->x - ROBOT_WIDTH / 2;
  int16_t y0 = robot->y - ROBOT_HEIGHT / 2;
  int16_t x1 = robot->x + ROBOT_WIDTH / 2;
  int16_t y1 = robot->y + ROBOT_HEIGHT / 2;
  printf("Robot:\n");
  printf("  x0 = %d, y0 = %d\n", x0, y0);
  printf("  x1 = %d, y1 = %d\n", x1, y1);
}

int main(void) {
  robot_t robot;
  robot_init(&robot);

  for (int i = 0; i < 100; i++) {
    robot_move_forward(&robot);
    robot_turn_left(&robot);
  }

  robot_draw(&robot);

  return 0;
}