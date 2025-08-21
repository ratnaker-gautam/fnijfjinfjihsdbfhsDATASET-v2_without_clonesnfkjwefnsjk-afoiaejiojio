//Falcon2-11B DATASET v1.0 Category: Task Scheduler ; Style: statistical
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char name[100];
    int priority;
    int duration;
} Task;

Task tasks[10];
int numTasks = 0;

void initialize_task_scheduler() {
    numTasks = 10;
    for (int i = 0; i < numTasks; i++) {
        Task task;
        strcpy(task.name, "Task ");
        task.priority = i % 10;
        task.duration = 1000 * i % 10;
        tasks[i] = task;
    }
}

void add_task(char* name, int priority, int duration) {
    Task task;
    strcpy(task.name, name);
    task.priority = priority;
    task.duration = duration;
    if (numTasks == 10) {
        printf("Task Scheduler is full.\n");
        return;
    }
    tasks[numTasks] = task;
    numTasks++;
}

Task get_task(int maxPriority) {
    Task highestPriorityTask = tasks[0];
    for (int i = 1; i < numTasks; i++) {
        if (tasks[i].priority > highestPriorityTask.priority) {
            highestPriorityTask = tasks[i];
        }
    }
    return highestPriorityTask;
}

void schedule_tasks(Task* tasks, int numTasks) {
    for (int i = 0; i < numTasks; i++) {
        Task task = get_task(i);
        if (i == 0) {
            printf("Scheduling Task: %s\n", task.name);
            printf("Priority: %d\n", task.priority);
            printf("Duration: %d\n", task.duration);
        }
        for (int j = 0; j < numTasks; j++) {
            if (j!= i && tasks[j].priority > task.priority || (tasks[j].priority == task.priority && tasks[j].duration < task.duration)) {
                printf("Task %s has been rescheduled.\n", tasks[j].name);
                task = tasks[j];
            }
        }
        printf("Scheduled Task: %s\n", task.name);
        printf("Priority: %d\n", task.priority);
        printf("Duration: %d\n", task.duration);
    }
}

void print_scheduled_tasks(Task* tasks, int numTasks) {
    for (int i = 0; i < numTasks; i++) {
        Task task = get_task(i);
        printf("Scheduled Task: %s\n", task.name);
        printf("Priority: %d\n", task.priority);
        printf("Duration: %d\n", task.duration);
    }
}

int main() {
    initialize_task_scheduler();
    add_task("Task 1", 5, 1000);
    add_task("Task 2", 8, 2000);
    add_task("Task 3", 4, 5000);
    add_task("Task 4", 3, 8000);
    add_task("Task 5", 9, 6000);
    add_task("Task 6", 7, 10000);
    add_task("Task 7", 2, 12000);
    add_task("Task 8", 1, 15000);
    add_task("Task 9", 6, 18000);
    add_task("Task 10", 10, 20000);

    Task task = get_task(0);
    schedule_tasks(tasks, numTasks);
    print_scheduled_tasks(tasks, numTasks);

    return 0;
}