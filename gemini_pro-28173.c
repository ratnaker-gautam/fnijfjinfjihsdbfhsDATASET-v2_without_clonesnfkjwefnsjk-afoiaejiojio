//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define ROBOT_STATE_IDLE    0
#define ROBOT_STATE_MOVING  1
#define ROBOT_STATE_STOPPED 2

typedef struct {
  int state;
  int x;
  int y;
  int angle;
  int speed;
} robot_t;

robot_t robot;

pthread_mutex_t robot_lock;

void *robot_move_thread(void *arg) {
  while (1) {
    pthread_mutex_lock(&robot_lock);

    if (robot.state == ROBOT_STATE_MOVING) {
      robot.x += robot.speed * cos(robot.angle);
      robot.y += robot.speed * sin(robot.angle);
    }

    pthread_mutex_unlock(&robot_lock);
  }

  return NULL;
}

void robot_init() {
  pthread_mutex_init(&robot_lock, NULL);

  robot.state = ROBOT_STATE_IDLE;
  robot.x = 0;
  robot.y = 0;
  robot.angle = 0;
  robot.speed = 0;

  pthread_t thread;
  pthread_create(&thread, NULL, robot_move_thread, NULL);
}

void robot_move(int angle, int speed) {
  pthread_mutex_lock(&robot_lock);

  robot.state = ROBOT_STATE_MOVING;
  robot.angle = angle;
  robot.speed = speed;

  pthread_mutex_unlock(&robot_lock);
}

void robot_stop() {
  pthread_mutex_lock(&robot_lock);

  robot.state = ROBOT_STATE_STOPPED;

  pthread_mutex_unlock(&robot_lock);
}

int main() {
  robot_init();

  robot_move(0, 10);
  sleep(5);
  robot_stop();

  return 0;
}