//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_TIME_TRAVEL 100
#define MAX_YEAR 9999
#define MAX_MONTH 12
#define MAX_DAY 31
#define MAX_HOUR 23
#define MAX_MINUTE 59
#define MAX_SECOND 59

typedef struct {
    int year;
    int month;
    int day;
    int hour;
    int minute;
    int second;
} Time;

void print_time(Time t) {
    printf("%04d-%02d-%02d %02d:%02d:%02d", t.year, t.month, t.day, t.hour, t.minute, t.second);
}

int main() {
    srand(time(NULL));
    int num_time_travels = rand() % MAX_TIME_TRAVEL + 1;
    Time start_time, end_time;
    start_time.year = rand() % MAX_YEAR;
    start_time.month = rand() % MAX_MONTH;
    start_time.day = rand() % MAX_DAY;
    start_time.hour = rand() % MAX_HOUR;
    start_time.minute = rand() % MAX_MINUTE;
    start_time.second = rand() % MAX_SECOND;
    end_time = start_time;

    printf("You are about to embark on a time travel journey!\n");
    printf("You will travel through time %d times.\n", num_time_travels);

    for (int i = 0; i < num_time_travels; i++) {
        int direction = rand() % 2;
        int duration = rand() % MAX_YEAR + 1;

        if (direction) {
            end_time.year += duration;
        } else {
            end_time.year -= duration;
        }

        if (end_time.year < 0) {
            end_time.year = 0;
        } else if (end_time.year > MAX_YEAR) {
            end_time.year = MAX_YEAR;
        }

        end_time.month = rand() % MAX_MONTH;
        end_time.day = rand() % MAX_DAY;
        end_time.hour = rand() % MAX_HOUR;
        end_time.minute = rand() % MAX_MINUTE;
        end_time.second = rand() % MAX_SECOND;

        printf("Time travel %d: ", i+1);
        print_time(start_time);
        printf(" -> ");
        print_time(end_time);
        printf("\n");

        start_time = end_time;
    }

    return 0;
}