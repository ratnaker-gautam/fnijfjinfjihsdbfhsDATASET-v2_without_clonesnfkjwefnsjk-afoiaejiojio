//MISTRAL-7B DATASET v1.0 Category: Time Travel Simulator ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_STEPS 10

typedef struct {
    char line[MAX_LINE_LENGTH];
    time_t timestamp;
} TimeLineEntry;

void print_timeline(TimeLineEntry timeline[]) {
    for (int i = 0; i < 10; i++) {
        struct tm *time_info = localtime(&timeline[i].timestamp);
        printf("[%d-%d-%d %H:%M:%S] %s\n", time_info->tm_year + 1900, time_info->tm_mon + 1, time_info->tm_mday, time_info->tm_hour, time_info->tm_min, time_info->tm_sec, timeline[i].line);
    }
}

void travel_back_in_time(TimeLineEntry timeline[], int steps) {
    for (int i = 0; i < steps; i++) {
        if (i == 0) {
            printf("You are now traveling back in time.\n");
        }

        if (i > 0) {
            printf("Traveling back %d steps...\n", i);
        }

        if (i >= MAX_NUM_STEPS || i >= 0 && i < 10 && timeline[i - 1].timestamp > timeline[i].timestamp) {
            printf("Error: Cannot travel back in time further.\n");
            break;
        }

        if (i < 10 && timeline[i].timestamp > timeline[i - 1].timestamp) {
            printf("Error: Cannot travel back in time to a point with an earlier timestamp.\n");
            break;
        }

        TimeLineEntry backup = timeline[i];
        memmove(&timeline[i], &timeline[i - 1], sizeof(TimeLineEntry));
        memmove(&timeline[i + 1], &backup, sizeof(TimeLineEntry));
    }
}

int main() {
    TimeLineEntry timeline[MAX_NUM_STEPS];

    for (int i = 0; i < 10; i++) {
        printf("Enter line %d: ", i + 1);
        fgets(timeline[i].line, MAX_LINE_LENGTH, stdin);
        timeline[i].line[strcspn(timeline[i].line, "\n")] = '\0';
        timeline[i].timestamp = time(NULL);
    }

    printf("\nYour current timeline:\n");
    print_timeline(timeline);

    int steps;
    printf("\nHow many steps do you want to travel back in time? ");
    scanf("%d", &steps);

    travel_back_in_time(timeline, steps);

    printf("\nYour updated timeline after traveling back in time:\n");
    print_timeline(timeline);

    return 0;
}