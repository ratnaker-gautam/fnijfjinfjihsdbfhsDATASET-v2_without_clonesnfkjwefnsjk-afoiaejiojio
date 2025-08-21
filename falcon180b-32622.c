//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TIME_TRAVELS 100
#define MAX_TIME_TRAVEL_LENGTH 100

typedef struct {
    int start_year;
    int end_year;
    int duration;
} TimeTravel;

int main() {
    TimeTravel time_travels[MAX_TIME_TRAVELS];
    int num_time_travels = 0;

    srand(time(NULL));

    while (num_time_travels < MAX_TIME_TRAVELS) {
        int start_year = rand() % 1000 + 1;
        int end_year = rand() % 3000 + 1;
        int duration = rand() % 100 + 1;

        if (end_year < start_year) {
            end_year += 1000;
        }

        if (duration > end_year - start_year) {
            duration = end_year - start_year;
        }

        time_travels[num_time_travels] = (TimeTravel) {
           .start_year = start_year,
           .end_year = end_year,
           .duration = duration
        };

        num_time_travels++;
    }

    for (int i = 0; i < num_time_travels; i++) {
        printf("Time travel #%d:\n", i + 1);
        printf("  Start year: %d\n", time_travels[i].start_year);
        printf("  End year: %d\n", time_travels[i].end_year);
        printf("  Duration: %d years\n\n", time_travels[i].duration);
    }

    return 0;
}