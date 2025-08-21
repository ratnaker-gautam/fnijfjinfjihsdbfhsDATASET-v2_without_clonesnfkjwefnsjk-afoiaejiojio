//GEMINI-pro DATASET v1.0 Category: Task Scheduler ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define MAX_TASKS 10
#define MAX_TASK_NAME_LEN 32
#define MAX_TASK_CMD_LEN 128

typedef struct {
    char name[MAX_TASK_NAME_LEN];
    char cmd[MAX_TASK_CMD_LEN];
    int interval;
    time_t last_run;
} task_t;

task_t tasks[MAX_TASKS];
int num_tasks = 0;

int add_task(char *name, char *cmd, int interval) {
    if (num_tasks >= MAX_TASKS) {
        return -1;
    }

    strcpy(tasks[num_tasks].name, name);
    strcpy(tasks[num_tasks].cmd, cmd);
    tasks[num_tasks].interval = interval;
    tasks[num_tasks].last_run = 0;

    num_tasks++;

    return 0;
}

int load_tasks_from_file(char *filename) {
    FILE *fp;
    char buf[1024];
    char *line;
    char *name, *cmd, *interval;
    int i;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        return -1;
    }

    while (fgets(buf, sizeof(buf), fp) != NULL) {
        line = strtok(buf, " ");
        if (line == NULL) {
            continue;
        }

        name = line;

        line = strtok(NULL, " ");
        if (line == NULL) {
            continue;
        }

        cmd = line;

        line = strtok(NULL, " ");
        if (line == NULL) {
            continue;
        }

        interval = line;

        add_task(name, cmd, atoi(interval));
    }

    fclose(fp);

    return 0;
}

int save_tasks_to_file(char *filename) {
    FILE *fp;
    int i;

    fp = fopen(filename, "w");
    if (fp == NULL) {
        return -1;
    }

    for (i = 0; i < num_tasks; i++) {
        fprintf(fp, "%s %s %d\n", tasks[i].name, tasks[i].cmd, tasks[i].interval);
    }

    fclose(fp);

    return 0;
}

int run_tasks() {
    int i;
    time_t now;

    now = time(NULL);

    for (i = 0; i < num_tasks; i++) {
        if (now >= tasks[i].last_run + tasks[i].interval) {
            system(tasks[i].cmd);
            tasks[i].last_run = now;
        }
    }

    return 0;
}

int main(int argc, char *argv[]) {
    char *filename;

    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    filename = argv[1];

    if (load_tasks_from_file(filename) != 0) {
        fprintf(stderr, "Error loading tasks from file %s\n", filename);
        return 1;
    }

    while (1) {
        run_tasks();
        sleep(1);
    }

    return 0;
}