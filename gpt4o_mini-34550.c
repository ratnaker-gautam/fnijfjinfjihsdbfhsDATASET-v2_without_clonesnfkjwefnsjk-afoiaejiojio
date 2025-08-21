//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <string.h>
#include <time.h>

#define MAX_TASKS 10
#define TASK_NAME_LEN 50

typedef struct Task {
    char name[TASK_NAME_LEN];
    int interval; // in seconds
    time_t lastRun;
    void (*execute)(void);
} Task;

Task taskList[MAX_TASKS];
int taskCount = 0;

void alarmHandler(int sig) {
    for (int i = 0; i < taskCount; i++) {
        if (difftime(time(NULL), taskList[i].lastRun) >= taskList[i].interval) {
            taskList[i].execute();
            taskList[i].lastRun = time(NULL);
        }
    }
}

void addTask(char *name, int interval, void (*execute)(void)) {
    if (taskCount < MAX_TASKS) {
        strncpy(taskList[taskCount].name, name, TASK_NAME_LEN);
        taskList[taskCount].interval = interval;
        taskList[taskCount].lastRun = time(NULL);
        taskList[taskCount].execute = execute;
        taskCount++;
    } else {
        fprintf(stderr, "Task limit reached!\n");
    }
}

void simpleTask() {
    printf("Executing simpleTask: %s\n", ctime(&(time_t){time(NULL)}));
}

void anotherTask() {
    printf("Running anotherTask: %s\n", ctime(&(time_t){time(NULL)}));
}

void taskForker() {
    pid_t pid = fork();
    if (pid == 0) {
        printf("Forked child process for a new task: %d at %s\n", getpid(), ctime(&(time_t){time(NULL)}));
        sleep(3); // Simulating work done by child
        printf("Child process completed its task: %d\n", getpid());
        exit(0);
    } else if (pid < 0) {
        fprintf(stderr, "Fork failed!\n");
    } else {
        printf("Parent process created task, child PID: %d\n", pid);
    }
}

void periodicTask() {
    printf("Periodic Task Triggered: %s\n", ctime(&(time_t){time(NULL)}));
    taskForker();
}

void initScheduler() {
    signal(SIGALRM, alarmHandler);
    ualarm(1000000, 1000000); // 1 second
}

void listTasks() {
    printf("Current Tasks:\n");
    for (int i = 0; i < taskCount; i++) {
        printf("Task %d: %s, Interval: %d seconds\n", i + 1, taskList[i].name, taskList[i].interval);
    }
}

int main() {
    printf("C Task Scheduler\n");
    
    addTask("Simple Task", 2, simpleTask);
    addTask("Another Task", 5, anotherTask);
    addTask("Periodic Task with Fork", 3, periodicTask);

    initScheduler();
    
    while (1) {
        listTasks();
        sleep(10); // Sleep to avoid flooding the console
    }

    return 0;
}