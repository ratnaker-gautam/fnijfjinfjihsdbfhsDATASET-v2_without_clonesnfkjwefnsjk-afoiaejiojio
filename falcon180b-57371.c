//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_YEAR 9999
#define MIN_YEAR 1000

struct date {
    int day;
    int month;
    int year;
};

int is_leap_year(int year) {
    if (year % 4 == 0) {
        if (year % 100 == 0) {
            if (year % 400 == 0) {
                return 1;
            } else {
                return 0;
            }
        } else {
            return 1;
        }
    } else {
        return 0;
    }
}

void print_date(struct date *date) {
    printf("%02d/%02d/%04d\n", date->day, date->month, date->year);
}

int main() {
    srand(time(NULL));
    int destination_year = rand() % (MAX_YEAR - MIN_YEAR + 1) + MIN_YEAR;
    struct date destination_date;
    destination_date.year = destination_year;
    destination_date.month = 1;
    destination_date.day = 1;
    printf("Welcome to the Medieval Time Travel Simulator!\n");
    printf("You are about to embark on a journey through time to the year %04d.\n", destination_year);
    printf("Please make sure your seatbelt is fastened and your wand is securely stowed.\n");
    printf("3...2...1...\n");
    system("sleep 1");
    printf("Blast off!\n");
    system("sleep 1");
    printf("Wormhole engaged.\n");
    system("sleep 1");
    printf("Time vortex stabilized.\n");
    system("sleep 1");
    printf("Approaching destination...\n");
    system("sleep 1");
    printf("Arrival at %02d/%02d/%04d.\n", destination_date.day, destination_date.month, destination_date.year);
    system("sleep 1");
    return 0;
}