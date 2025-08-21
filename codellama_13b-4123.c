//Code Llama-13B DATASET v1.0 Category: System boot optimizer ; Style: complex
/*
 * system_boot_optimizer.c
 *
 *  Created on: Jan 10, 2023
 *      Author: John Doe
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define BUFFER_SIZE 1024

typedef struct {
    char *name;
    int priority;
} Task;

Task tasks[] = {
    {"Task 1", 1},
    {"Task 2", 2},
    {"Task 3", 3},
    {"Task 4", 4},
    {"Task 5", 5},
    {"Task 6", 6},
    {"Task 7", 7},
    {"Task 8", 8},
    {"Task 9", 9},
    {"Task 10", 10}
};

int main() {
    int i, j;
    char line[BUFFER_SIZE];
    FILE *fp;

    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        perror("Error opening file");
        exit(1);
    }

    while (fgets(line, BUFFER_SIZE, fp) != NULL) {
        for (i = 0; i < 10; i++) {
            if (strcmp(line, tasks[i].name) == 0) {
                tasks[i].priority = tasks[i].priority + 1;
                break;
            }
        }
    }

    fclose(fp);

    for (i = 0; i < 10; i++) {
        for (j = i + 1; j < 10; j++) {
            if (tasks[i].priority < tasks[j].priority) {
                Task temp = tasks[i];
                tasks[i] = tasks[j];
                tasks[j] = temp;
            }
        }
    }

    for (i = 0; i < 10; i++) {
        printf("%s has priority %d\n", tasks[i].name, tasks[i].priority);
    }

    return 0;
}