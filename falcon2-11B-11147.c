//Falcon2-11B DATASET v1.0 Category: Task Scheduler ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <signal.h>

#define MAX_TASKS 10
#define MAX_ARGS 20

typedef struct task_struct {
    char *name;
    int pid;
    int status;
    int cputime;
    int prior;
    int arg_count;
    char *args[MAX_ARGS];
    struct task_struct *next;
} task_t;

task_t *task_head = NULL;

void print_tasks() {
    task_t *task = task_head;
    while (task!= NULL) {
        printf("Task Name: %s\n", task->name);
        printf("PID: %d\n", task->pid);
        printf("Status: %d\n", task->status);
        printf("CPU Time: %d\n", task->cputime);
        printf("Prior: %d\n", task->prior);
        printf("Arg Count: %d\n", task->arg_count);
        printf("Args: ");
        for (int i = 0; i < task->arg_count; i++) {
            printf("%s ", task->args[i]);
        }
        printf("\n");
        task = task->next;
    }
}

void add_task(char *task_name, int pid, int status, int cputime, int prior, char *args[]) {
    task_t *new_task = (task_t *)malloc(sizeof(task_t));
    strcpy(new_task->name, task_name);
    new_task->pid = pid;
    new_task->status = status;
    new_task->cputime = cputime;
    new_task->prior = prior;
    new_task->arg_count = strlen(args);
    if (new_task->arg_count > 0) {
        strcpy(new_task->args[0], args[0]);
        for (int i = 1; i < new_task->arg_count; i++) {
            strcpy(new_task->args[i], args[i]);
        }
    }
    new_task->next = NULL;
    task_t *current = task_head;
    if (task_head == NULL) {
        task_head = new_task;
    } else {
        while (current->next!= NULL) {
            current = current->next;
        }
        current->next = new_task;
    }
}

void run_tasks() {
    task_t *current = task_head;
    while (current!= NULL) {
        if (current->status == 0) {
            if (current->pid > 0) {
                kill(current->pid, SIGKILL);
            }
            current->status = -1;
        }
        current = current->next;
    }
}

int main() {
    task_t *current = task_head;
    while (current!= NULL) {
        print_tasks();
        printf("\n");
        current = current->next;
    }
    return 0;
}