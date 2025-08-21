//GEMINI-pro DATASET v1.0 Category: Task Scheduler ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>
#include <fcntl.h>

#define MAX_TASKS 100
#define MAX_TASK_NAME_LENGTH 20
#define MAX_TASK_COMMAND_LENGTH 100
#define MAX_TASK_ARGS 10

struct task {
    char name[MAX_TASK_NAME_LENGTH];
    char command[MAX_TASK_COMMAND_LENGTH];
    char args[MAX_TASK_ARGS][MAX_TASK_NAME_LENGTH];
    int num_args;
    time_t scheduled_time;
};

struct task_scheduler {
    struct task tasks[MAX_TASKS];
    int num_tasks;
};

void add_task(struct task_scheduler *scheduler, struct task *task) {
    if (scheduler->num_tasks == MAX_TASKS) {
        fprintf(stderr, "Error: too many tasks\n");
        return;
    }

    scheduler->tasks[scheduler->num_tasks++] = *task;
}

void print_tasks(struct task_scheduler *scheduler) {
    for (int i = 0; i < scheduler->num_tasks; i++) {
        printf("%s: %s", scheduler->tasks[i].name, scheduler->tasks[i].command);
        for (int j = 0; j < scheduler->tasks[i].num_args; j++) {
            printf(" %s", scheduler->tasks[i].args[j]);
        }
        printf("\n");
    }
}

void run_tasks(struct task_scheduler *scheduler) {
    time_t now = time(NULL);

    for (int i = 0; i < scheduler->num_tasks; i++) {
        if (scheduler->tasks[i].scheduled_time <= now) {
            int pid = fork();

            if (pid == 0) {
                // child process

                execvp(scheduler->tasks[i].command, scheduler->tasks[i].args);
                perror("execvp");
                exit(1);
            } else if (pid > 0) {
                // parent process

                int status;
                waitpid(pid, &status, 0);
            } else {
                // fork failed

                perror("fork");
            }
        }
    }
}

int main(int argc, char **argv) {
    struct task_scheduler scheduler;
    scheduler.num_tasks = 0;

    FILE *fp = fopen("tasks.txt", "r");
    if (fp == NULL) {
        perror("fopen");
        return 1;
    }

    char line[1024];
    while (fgets(line, sizeof(line), fp) != NULL) {
        struct task task;

        // parse the line

        char *name = strtok(line, ":");
        char *command = strtok(NULL, ":");
        char *args = strtok(NULL, "\n");

        strcpy(task.name, name);
        strcpy(task.command, command);

        int num_args = 0;
        char *arg = strtok(args, " ");
        while (arg != NULL) {
            strcpy(task.args[num_args++], arg);
            arg = strtok(NULL, " ");
        }

        task.num_args = num_args;

        // add the task to the scheduler

        add_task(&scheduler, &task);
    }

    fclose(fp);

    print_tasks(&scheduler);

    run_tasks(&scheduler);

    return 0;
}