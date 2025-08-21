//Code Llama-13B DATASET v1.0 Category: Task Scheduler ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TASKS 10

typedef struct {
  char name[100];
  char description[100];
  int duration;
  int priority;
} Task;

void print_tasks(Task tasks[], int num_tasks) {
  printf("Tasks:\n");
  for (int i = 0; i < num_tasks; i++) {
    printf("%s: %s (%d minutes, priority %d)\n", tasks[i].name, tasks[i].description, tasks[i].duration, tasks[i].priority);
  }
}

int get_priority(Task task) {
  return task.priority;
}

void sort_tasks_by_priority(Task tasks[], int num_tasks) {
  int i, j;
  Task temp;
  for (i = 0; i < num_tasks - 1; i++) {
    for (j = i + 1; j < num_tasks; j++) {
      if (get_priority(tasks[i]) > get_priority(tasks[j])) {
        temp = tasks[i];
        tasks[i] = tasks[j];
        tasks[j] = temp;
      }
    }
  }
}

int main() {
  Task tasks[MAX_TASKS] = {
    {"Task 1", "Write a C program", 30, 5},
    {"Task 2", "Read a book", 60, 4},
    {"Task 3", "Solve a puzzle", 15, 3},
    {"Task 4", "Exercise", 30, 2},
    {"Task 5", "Eat a meal", 5, 1}
  };

  print_tasks(tasks, MAX_TASKS);
  sort_tasks_by_priority(tasks, MAX_TASKS);
  print_tasks(tasks, MAX_TASKS);

  return 0;
}