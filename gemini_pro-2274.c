//GEMINI-pro DATASET v1.0 Category: Task Scheduler ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <time.h>

#define MAX_TASKS 10
#define MAX_NAME_LEN 20
#define MAX_CMD_LEN 100

typedef struct task {
    char name[MAX_NAME_LEN];
    char cmd[MAX_CMD_LEN];
    time_t start_time;
} task_t;

int main(int argc, char *argv[]) {
    int fd;
    task_t tasks[MAX_TASKS];
    int num_tasks = 0;

    // Open the task file
    fd = open("tasks.txt", O_RDWR | O_CREAT, 0644);
    if (fd == -1) {
        perror("open");
        exit(1);
    }

    // Read the tasks from the file
    while (read(fd, &tasks[num_tasks], sizeof(task_t)) > 0) {
        num_tasks++;
    }

    // Create a new task
    if (argc == 3) {
        strncpy(tasks[num_tasks].name, argv[1], MAX_NAME_LEN);
        strncpy(tasks[num_tasks].cmd, argv[2], MAX_CMD_LEN);
        tasks[num_tasks].start_time = time(NULL);
        num_tasks++;
    }

    // Write the tasks to the file
    lseek(fd, 0, SEEK_SET);
    write(fd, tasks, sizeof(task_t) * num_tasks);

    // Close the file
    close(fd);

    // Run the tasks
    for (int i = 0; i < num_tasks; i++) {
        if (time(NULL) >= tasks[i].start_time) {
            system(tasks[i].cmd);
        }
    }

    return 0;
}