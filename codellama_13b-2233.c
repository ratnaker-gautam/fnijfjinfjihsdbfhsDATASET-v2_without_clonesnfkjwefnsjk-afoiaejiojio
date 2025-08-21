//Code Llama-13B DATASET v1.0 Category: Time Travel Simulator ; Style: energetic
// Time Travel Simulator

#include <stdio.h>
#include <stdlib.h>

#define MAX_YEARS 100

typedef struct {
    int year;
    int month;
    int day;
} Date;

typedef struct {
    int hour;
    int minute;
    int second;
} Time;

typedef struct {
    Date date;
    Time time;
} Timestamp;

void print_date(Date date) {
    printf("%d-%d-%d\n", date.year, date.month, date.day);
}

void print_time(Time time) {
    printf("%d:%d:%d\n", time.hour, time.minute, time.second);
}

void print_timestamp(Timestamp timestamp) {
    print_date(timestamp.date);
    print_time(timestamp.time);
}

Timestamp get_current_timestamp() {
    Timestamp timestamp;
    timestamp.date.year = 2023;
    timestamp.date.month = 5;
    timestamp.date.day = 23;
    timestamp.time.hour = 12;
    timestamp.time.minute = 30;
    timestamp.time.second = 0;
    return timestamp;
}

void travel_back_in_time(Timestamp timestamp) {
    printf("Traveling back in time to ");
    print_timestamp(timestamp);
    printf("...\n");
}

void travel_forward_in_time(Timestamp timestamp) {
    printf("Traveling forward in time to ");
    print_timestamp(timestamp);
    printf("...\n");
}

int main() {
    Timestamp current_timestamp = get_current_timestamp();
    print_timestamp(current_timestamp);

    Timestamp past_timestamp;
    past_timestamp.date.year = 1999;
    past_timestamp.date.month = 12;
    past_timestamp.date.day = 31;
    past_timestamp.time.hour = 23;
    past_timestamp.time.minute = 59;
    past_timestamp.time.second = 59;
    travel_back_in_time(past_timestamp);

    Timestamp future_timestamp;
    future_timestamp.date.year = 2050;
    future_timestamp.date.month = 1;
    future_timestamp.date.day = 1;
    future_timestamp.time.hour = 0;
    future_timestamp.time.minute = 0;
    future_timestamp.time.second = 0;
    travel_forward_in_time(future_timestamp);

    return 0;
}