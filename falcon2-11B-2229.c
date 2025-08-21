//Falcon2-11B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int arrivalTime;
    int burstTime;
    int priority;
} Task;

Task tasks[100];
int numTasks = 0;

void insertTask(int arrivalTime, int burstTime, int priority) {
    Task newTask;
    newTask.arrivalTime = arrivalTime;
    newTask.burstTime = burstTime;
    newTask.priority = priority;
    tasks[numTasks++] = newTask;
}

void printTasks() {
    for (int i = 0; i < numTasks; i++) {
        printf("Arrival Time: %d\n", tasks[i].arrivalTime);
        printf("Burst Time: %d\n", tasks[i].burstTime);
        printf("Priority: %d\n", tasks[i].priority);
        printf("\n");
    }
}

void shortTermScheduling() {
    int minTime = 0;
    int minTaskIndex = 0;
    for (int i = 0; i < numTasks; i++) {
        if (tasks[i].arrivalTime < minTime) {
            minTime = tasks[i].arrivalTime;
            minTaskIndex = i;
        }
    }
    printf("Short-term scheduling: task %d\n", minTaskIndex);
}

void roundRobinScheduling() {
    int currentTaskIndex = 0;
    int remainingTime = tasks[currentTaskIndex].burstTime;
    int timeElapsed = 0;
    while (remainingTime > 0) {
        timeElapsed += 1;
        remainingTime -= 1;
        if (currentTaskIndex == numTasks - 1) {
            currentTaskIndex = 0;
        } else {
            currentTaskIndex += 1;
        }
        printf("Time elapsed: %d\n", timeElapsed);
    }
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        int arrivalTime = rand() % 1000;
        int burstTime = rand() % 1000;
        int priority = rand() % 10;
        insertTask(arrivalTime, burstTime, priority);
    }
    printTasks();
    shortTermScheduling();
    roundRobinScheduling();
    return 0;
}