//MISTRAL-7B DATASET v1.0 Category: Time Travel Simulator ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_TIME_LINE 100
#define MAX_NAME_LEN 20

typedef struct TimeLine {
    int time;
    char name[MAX_NAME_LEN + 1];
} TimeLine;

TimeLine timeLine[MAX_TIME_LINE];
int currentTime = 0;

void printTimeLine() {
    int i;
    printf("Current Time: %d\n", currentTime);
    printf("-----------------------\n");
    for (i = 0; i < currentTime; i++) {
        printf("%03d: %s\n", timeLine[i].time, timeLine[i].name);
    }
}

void travelBackInTime(int steps) {
    int i, index;
    if (currentTime - steps < 0) {
        printf("Error: Cannot travel back in time further than the beginning.\n");
        return;
    }
    index = currentTime - steps;
    for (i = currentTime - 1; i >= index; i--) {
        timeLine[i + steps] = timeLine[i];
    }
    currentTime -= steps;
}

void addEvent(int time, const char *name) {
    if (currentTime >= MAX_TIME_LINE - 1) {
        printf("Error: Time line is full.\n");
        return;
    }
    strcpy(timeLine[currentTime].name, name);
    timeLine[currentTime].time = time;
    currentTime++;
}

int main() {
    int i;
    srand(time(NULL));

    for (i = 0; i < 10; i++) {
        addEvent(rand() % 100 + 1, "Event");
    }

    printTimeLine();

    travelBackInTime(5);
    printTimeLine();

    travelBackInTime(5);
    printTimeLine();

    travelBackInTime(5);
    printTimeLine();

    return 0;
}