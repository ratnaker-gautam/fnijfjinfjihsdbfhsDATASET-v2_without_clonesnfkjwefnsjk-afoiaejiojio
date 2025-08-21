//GEMINI-pro DATASET v1.0 Category: Task Scheduler ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <signal.h>
#include <errno.h>

#define NUM_TASKS 5

struct task {
    int pid;
    time_t start_time;
    time_t end_time;
    char *command;
};

struct task tasks[NUM_TASKS];

void create_task(int i, char *command) {
    tasks[i].pid = fork();
    if (tasks[i].pid < 0) {
        perror("fork");
        exit(1);
    } else if (tasks[i].pid == 0) {
        // child process
        execlp(command, command, NULL);
        perror("execlp");
        exit(1);
    } else {
        // parent process
        tasks[i].start_time = time(NULL);
    }
}

void schedule_tasks() {
    while (1) {
        // check for any tasks that have finished
        for (int i = 0; i < NUM_TASKS; i++) {
            if (tasks[i].pid != 0 && tasks[i].end_time == 0) {
                int status;
                pid_t pid = waitpid(tasks[i].pid, &status, WNOHANG);
                if (pid == tasks[i].pid) {
                    tasks[i].end_time = time(NULL);
                }
            }
        }

        // check for any tasks that need to be started
        for (int i = 0; i < NUM_TASKS; i++) {
            if (tasks[i].pid == 0 && tasks[i].start_time != 0) {
                create_task(i, tasks[i].command);
            }
        }

        // sleep for one second
        sleep(1);
    }
}

void print_tasks() {
    printf("Tasks:\n");
    for (int i = 0; i < NUM_TASKS; i++) {
        printf("Task %d: %s\n", i, tasks[i].command);
        if (tasks[i].pid != 0) {
            printf("  PID: %d\n", tasks[i].pid);
            if (tasks[i].start_time != 0) {
                printf("  Start time: %s", ctime(&tasks[i].start_time));
            }
            if (tasks[i].end_time != 0) {
                printf("  End time: %s", ctime(&tasks[i].end_time));
            }
        }
    }
}

int main(int argc, char *argv[]) {
    // create tasks
    tasks[0].command = "ls";
    tasks[1].command = "ps";
    tasks[2].command = "top";
    tasks[3].command = "free";
    tasks[4].command = "df";

    // schedule tasks
    schedule_tasks();

    // print tasks
    print_tasks();

    return 0;
}