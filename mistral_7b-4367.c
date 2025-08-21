//MISTRAL-7B DATASET v1.0 Category: Greedy Algorithms ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUCKETS 100
#define MAX_RAIN_EVENTS 50

typedef struct {
    double rainfall;
    int index;
} RainEvent;

RainEvent rain_events[MAX_RAIN_EVENTS];
int bucket_capacity[MAX_BUCKETS];
int num_buckets, num_rain_events;

void initialize() {
    num_buckets = 0;
    num_rain_events = 0;

    for (int i = 0; i < MAX_BUCKETS; i++) {
        bucket_capacity[i] = 0;
    }
}

void add_rain_event(double rainfall) {
    if (num_rain_events >= MAX_RAIN_EVENTS) {
        printf("Error: Maximum number of rain events reached.\n");
        return;
    }

    rain_events[num_rain_events].rainfall = rainfall;
    rain_events[num_rain_events].index = num_rain_events;
    num_rain_events++;
}

int find_empty_bucket() {
    for (int i = 0; i < num_buckets; i++) {
        if (bucket_capacity[i] == 0) {
            return i;
        }
    }

    return -1;
}

void collect_rainwater() {
    int empty_bucket;
    RainEvent current_rain_event;

    while (num_rain_events > 0 && num_buckets < MAX_BUCKETS) {
        empty_bucket = find_empty_bucket();

        if (empty_bucket == -1) {
            printf("Error: Maximum number of buckets reached.\n");
            break;
        }

        current_rain_event = rain_events[0];

        if (bucket_capacity[empty_bucket] < current_rain_event.rainfall) {
            bucket_capacity[empty_bucket] += current_rain_event.rainfall;
            rain_events[0].index = -1;
            num_rain_events--;
            printf("Bucket %d collected rainwater of %0.2f liters from rain event %d.\n", empty_bucket, current_rain_event.rainfall, rain_events[0].index);
        } else {
            double water_collected = bucket_capacity[empty_bucket] < current_rain_event.rainfall ? bucket_capacity[empty_bucket] : current_rain_event.rainfall;
            bucket_capacity[empty_bucket] -= water_collected;
            current_rain_event.rainfall -= water_collected;
            rain_events[0].index = -1;
            num_rain_events--;
            printf("Bucket %d collected rainwater of %0.2f liters from rain event %d, leaving %0.2f liters in the bucket.\n", empty_bucket, water_collected, rain_events[0].index, bucket_capacity[empty_bucket]);
        }
    }
}

int main() {
    initialize();

    add_rain_event(10.5);
    add_rain_event(7.2);
    add_rain_event(12.1);
    add_rain_event(5.6);
    add_rain_event(15.3);
    add_rain_event(8.9);

    num_buckets = 5;
    collect_rainwater();

    return 0;
}