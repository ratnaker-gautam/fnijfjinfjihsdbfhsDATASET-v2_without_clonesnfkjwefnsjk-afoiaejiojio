//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: asynchronous
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <unistd.h>

// Robot state
typedef enum {
  STOPPED,
  FORWARD,
  BACKWARD,
  LEFT,
  RIGHT
} robot_state_t;

// Robot movement control
typedef struct {
  robot_state_t state;
  int speed;
} robot_movement_control_t;

// Robot movement control queue
typedef struct {
  robot_movement_control_t *queue[100];
  int head;
  int tail;
} robot_movement_control_queue_t;

// Robot movement control thread
void *robot_movement_control_thread(void *arg) {
  // Get the robot movement control queue
  robot_movement_control_queue_t *queue = (robot_movement_control_queue_t *)arg;

  // While the robot is not stopped
  while (queue->queue[queue->head]->state != STOPPED) {
    // Get the next robot movement control from the queue
    robot_movement_control_t *movement_control = queue->queue[queue->head];

    // Update the robot state
    switch (movement_control->state) {
      case FORWARD:
        printf("Moving forward at speed %d\n", movement_control->speed);
        break;
      case BACKWARD:
        printf("Moving backward at speed %d\n", movement_control->speed);
        break;
      case LEFT:
        printf("Turning left at speed %d\n", movement_control->speed);
        break;
      case RIGHT:
        printf("Turning right at speed %d\n", movement_control->speed);
        break;
      default:
        printf("Invalid robot state\n");
    }

    // Sleep for 100 milliseconds
    usleep(100000);

    // Increment the head of the queue
    queue->head++;
    if (queue->head == 100) {
      queue->head = 0;
    }
  }

  // Return NULL
  return NULL;
}

// Main function
int main() {
  // Create the robot movement control queue
  robot_movement_control_queue_t queue;
  queue.head = 0;
  queue.tail = 0;

  // Create the robot movement control thread
  pthread_t thread;
  pthread_create(&thread, NULL, robot_movement_control_thread, &queue);

  // Add robot movement controls to the queue
  queue.queue[queue.tail++] = &(robot_movement_control_t){FORWARD, 100};
  queue.queue[queue.tail++] = &(robot_movement_control_t){LEFT, 50};
  queue.queue[queue.tail++] = &(robot_movement_control_t){BACKWARD, 75};
  queue.queue[queue.tail++] = &(robot_movement_control_t){RIGHT, 25};
  queue.queue[queue.tail++] = &(robot_movement_control_t){STOPPED, 0};

  // Join the robot movement control thread
  pthread_join(thread, NULL);

  // Return 0
  return 0;
}