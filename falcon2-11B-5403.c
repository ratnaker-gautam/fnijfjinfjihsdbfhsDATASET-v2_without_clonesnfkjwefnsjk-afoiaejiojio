//Falcon2-11B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

int main() {
    pid_t pid;
    int priority;

    // Generate a random priority for each process
    srand(time(NULL));
    priority = rand() % 100;

    printf("Process %d with priority %d\n", getpid(), priority);

    sleep(2);

    printf("Process %d with priority %d\n", getpid(), priority);

    sleep(3);

    printf("Process %d with priority %d\n", getpid(), priority);

    sleep(4);

    printf("Process %d with priority %d\n", getpid(), priority);

    sleep(5);

    printf("Process %d with priority %d\n", getpid(), priority);

    sleep(6);

    printf("Process %d with priority %d\n", getpid(), priority);

    sleep(7);

    printf("Process %d with priority %d\n", getpid(), priority);

    sleep(8);

    printf("Process %d with priority %d\n", getpid(), priority);

    sleep(9);

    printf("Process %d with priority %d\n", getpid(), priority);

    sleep(10);

    printf("Process %d with priority %d\n", getpid(), priority);

    return 0;
}