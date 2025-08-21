//Falcon2-11B DATASET v1.0 Category: Time Travel Simulator ; Style: irregular
#include <stdio.h>
#include <stdlib.h>

struct time_travel {
    int year;
    int month;
    int day;
};

void print_time(struct time_travel* time) {
    printf("%d-%d-%d\n", time->year, time->month, time->day);
}

void set_time(struct time_travel* time, int year, int month, int day) {
    time->year = year;
    time->month = month;
    time->day = day;
}

void travel_time(struct time_travel* current_time, struct time_travel* destination_time) {
    if (current_time->year > destination_time->year) {
        printf("Cannot travel to the past, you will end up in a time paradox.\n");
        return;
    }
    
    int year_difference = destination_time->year - current_time->year;
    int month_difference = destination_time->month - current_time->month;
    int day_difference = destination_time->day - current_time->day;
    
    int new_year = current_time->year + year_difference;
    int new_month = current_time->month + month_difference;
    int new_day = current_time->day + day_difference;
    
    set_time(current_time, new_year, new_month, new_day);
}

int main() {
    struct time_travel current_time, destination_time;
    set_time(&current_time, 2022, 9, 12);
    set_time(&destination_time, 2023, 2, 14);
    
    print_time(&current_time);
    print_time(&destination_time);
    
    travel_time(&current_time, &destination_time);
    
    print_time(&current_time);
    
    return 0;
}