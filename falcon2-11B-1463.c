//Falcon2-11B DATASET v1.0 Category: Time Travel Simulator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DAYS 10000

int main() {
    int days = 0;
    int time_traveler = 0;
    int current_day = 0;
    int future_day = 0;
    int past_day = 0;
    int past_year = 0;
    int future_year = 0;
    int current_year = 0;
    int future_year_offset = 0;
    int past_year_offset = 0;

    srand(time(NULL));

    while (days < MAX_DAYS) {
        current_day = rand() % 365;
        current_year = rand() % 100;

        if (current_day == 1 && current_year % 4 == 0) {
            time_traveler = rand() % 3;
        }

        if (time_traveler == 0) {
            past_day = current_day - 1;
            past_year = current_year - 1;
            past_year_offset = 0;
        } else if (time_traveler == 1) {
            future_day = current_day + 1;
            future_year = current_year + 1;
            future_year_offset = 0;
        } else {
            past_day = current_day - 1;
            future_day = current_day + 1;
            past_year_offset = rand() % 100;
            future_year_offset = rand() % 100;
        }

        if (past_year + past_year_offset < 0) {
            past_year = 0;
            past_year_offset = 100 + past_year_offset;
        }

        if (future_year + future_year_offset > 100) {
            future_year = 100;
            future_year_offset = future_year_offset - 100;
        }

        printf("%d %d %d\n", current_year, current_day, time_traveler);
        printf("%d %d %d\n", past_year + past_year_offset, past_day, 0);
        printf("%d %d %d\n", future_year + future_year_offset, future_day, 0);

        days++;
        if (days % 1000 == 0) {
            printf("Traveled through %d days.\n", days);
        }
    }

    return 0;
}