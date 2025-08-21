//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/mman.h>
#include <sys/time.h>

#define NUM_CHILDREN 4
#define NUM_ITERATIONS 10

void run_child(int id) {
    char name[20];
    sprintf(name, "child_%d.txt", id);
    FILE *fp = fopen(name, "w");
    if (fp == NULL) {
        fprintf(stderr, "Child %d failed to open file\n", id);
        exit(1);
    }
    for (int i = 0; i < NUM_ITERATIONS; i++) {
        fprintf(fp, "Iteration %d for child %d\n", i, id);
        fflush(fp);
    }
    fclose(fp);
}

int main() {
    int child_pid[NUM_CHILDREN];
    int status;

    for (int i = 0; i < NUM_CHILDREN; i++) {
        child_pid[i] = fork();
        if (child_pid[i] < 0) {
            perror("Fork");
            exit(1);
        } else if (child_pid[i] == 0) {
            run_child(i);
            exit(0);
        }
    }

    for (int i = 0; i < NUM_CHILDREN; i++) {
        waitpid(child_pid[i], &status, 0);
    }

    return 0;
}