//GEMINI-pro DATASET v1.0 Category: Task Scheduler ; Style: irregular
// A unique and irregular C Task Scheduler example program

// Includes the necessary headers
#define _POSIX_C_SOURCE 200809L
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the task structure
typedef struct task {
  char *name;
  int priority;
  int arrival_time;
  int execution_time;
} task_t;

// Define the task queue
typedef struct task_queue {
  task_t *tasks;
  int size;
  int capacity;
} task_queue_t;

// Initialize the task queue
task_queue_t *initialize_task_queue(int capacity) {
  task_queue_t *queue = malloc(sizeof(task_queue_t));
  queue->tasks = malloc(sizeof(task_t) * capacity);
  queue->size = 0;
  queue->capacity = capacity;
  return queue;
}

// Free the task queue
void free_task_queue(task_queue_t *queue) {
  free(queue->tasks);
  free(queue);
}

// Enqueue a task
void enqueue_task(task_queue_t *queue, task_t task) {
  if (queue->size == queue->capacity) {
    queue->tasks = realloc(queue->tasks, sizeof(task_t) * queue->capacity * 2);
    queue->capacity *= 2;
  }
  queue->tasks[queue->size++] = task;
}

// Dequeue a task
task_t dequeue_task(task_queue_t *queue) {
  task_t task = queue->tasks[0];
  for (int i = 0; i < queue->size - 1; i++) {
    queue->tasks[i] = queue->tasks[i + 1];
  }
  queue->size--;
  return task;
}

// Print the task queue
void print_task_queue(task_queue_t *queue) {
  printf("\nTask Queue:\n");
  for (int i = 0; i < queue->size; i++) {
    printf("Task %s:\n", queue->tasks[i].name);
    printf("Priority: %d\n", queue->tasks[i].priority);
    printf("Arrival Time: %d\n", queue->tasks[i].arrival_time);
    printf("Execution Time: %d\n", queue->tasks[i].execution_time);
  }
}

// Define the task scheduler
typedef struct task_scheduler {
  int time;
  task_queue_t *ready_queue;
  task_queue_t *waiting_queue;
  task_queue_t *completed_queue;
} task_scheduler_t;

// Initialize the task scheduler
task_scheduler_t *initialize_task_scheduler() {
  task_scheduler_t *scheduler = malloc(sizeof(task_scheduler_t));
  scheduler->time = 0;
  scheduler->ready_queue = initialize_task_queue(10);
  scheduler->waiting_queue = initialize_task_queue(10);
  scheduler->completed_queue = initialize_task_queue(10);
  return scheduler;
}

// Free the task scheduler
void free_task_scheduler(task_scheduler_t *scheduler) {
  free_task_queue(scheduler->ready_queue);
  free_task_queue(scheduler->waiting_queue);
  free_task_queue(scheduler->completed_queue);
  free(scheduler);
}

// Add a task to the task scheduler
void add_task(task_scheduler_t *scheduler, task_t task) {
  if (task.arrival_time <= scheduler->time) {
    enqueue_task(scheduler->ready_queue, task);
  } else {
    enqueue_task(scheduler->waiting_queue, task);
  }
}

// Schedule the tasks
void schedule_tasks(task_scheduler_t *scheduler) {
  while (scheduler->ready_queue->size > 0 || scheduler->waiting_queue->size > 0) {
    // Check if there are any tasks in the waiting queue that are ready to be executed
    while (scheduler->waiting_queue->size > 0 &&
           scheduler->waiting_queue->tasks[0].arrival_time <= scheduler->time) {
      task_t task = dequeue_task(scheduler->waiting_queue);
      enqueue_task(scheduler->ready_queue, task);
    }

    // If there are no tasks in the ready queue, then wait for a task to arrive
    if (scheduler->ready_queue->size == 0) {
      scheduler->time++;
      continue;
    }

    // Get the next task from the ready queue
    task_t task = dequeue_task(scheduler->ready_queue);

    // Execute the task
    scheduler->time += task.execution_time;

    // Move the task to the completed queue
    enqueue_task(scheduler->completed_queue, task);
  }
}

// Print the task scheduler
void print_task_scheduler(task_scheduler_t *scheduler) {
  printf("\nTask Scheduler:\n");
  printf("Time: %d\n", scheduler->time);
  printf("\nReady Queue:\n");
  print_task_queue(scheduler->ready_queue);
  printf("\nWaiting Queue:\n");
  print_task_queue(scheduler->waiting_queue);
  printf("\nCompleted Queue:\n");
  print_task_queue(scheduler->completed_queue);
}

// Main function
int main() {
  // Initialize the task scheduler
  task_scheduler_t *scheduler = initialize_task_scheduler();

  // Add tasks to the task scheduler
  task_t task1 = {"Task 1", 1, 0, 5};
  add_task(scheduler, task1);
  task_t task2 = {"Task 2", 2, 3, 10};
  add_task(scheduler, task2);
  task_t task3 = {"Task 3", 3, 6, 15};
  add_task(scheduler, task3);

  // Schedule the tasks
  schedule_tasks(scheduler);

  // Print the task scheduler
  print_task_scheduler(scheduler);

  // Free the task scheduler
  free_task_scheduler(scheduler);

  return 0;
}