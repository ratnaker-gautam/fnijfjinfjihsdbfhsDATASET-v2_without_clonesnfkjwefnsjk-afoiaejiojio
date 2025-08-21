//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define NUM_YEARS 100
#define NUM_MONTHS 12
#define NUM_DAYS 30

struct date {
    int year;
    int month;
    int day;
};

struct date current_date = { 2022, 6, 1 };

void print_date(struct date d) {
    printf("%d-%d-%d\n", d.year, d.month, d.day);
}

int main() {
    srand(time(NULL));

    int num_jumps = rand() % 10 + 1;
    printf("You have %d time jumps available.\n", num_jumps);

    for (int i = 0; i < num_jumps; i++) {
        int direction = rand() % 2;
        int amount = rand() % (NUM_YEARS * NUM_MONTHS * NUM_DAYS) + 1;

        if (direction == 0) {
            current_date.year += amount / (NUM_YEARS * NUM_MONTHS * NUM_DAYS);
            current_date.month += (amount % (NUM_YEARS * NUM_MONTHS)) / NUM_MONTHS;
            current_date.day += amount % NUM_MONTHS;

            if (current_date.month > NUM_MONTHS) {
                current_date.month = 1;
                current_date.year++;
            }

            if (current_date.day > NUM_DAYS) {
                current_date.day = 1;
                current_date.month++;
            }
        } else {
            current_date.year -= amount / (NUM_YEARS * NUM_MONTHS * NUM_DAYS);
            current_date.month -= (amount % (NUM_YEARS * NUM_MONTHS)) / NUM_MONTHS;
            current_date.day -= amount % NUM_MONTHS;

            if (current_date.month < 1) {
                current_date.month = NUM_MONTHS;
                current_date.year--;
            }

            if (current_date.day < 1) {
                current_date.day = NUM_DAYS;
                current_date.month--;
            }
        }

        print_date(current_date);
    }

    return 0;
}