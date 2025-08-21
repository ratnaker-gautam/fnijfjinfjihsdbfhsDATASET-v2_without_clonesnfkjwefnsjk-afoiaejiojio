//Falcon2-11B DATASET v1.0 Category: Time Travel Simulator ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>

#define TIME_BUFFER_SIZE 1000

struct time_buffer {
    char* time;
    int count;
};

struct time_buffer time_buffers[TIME_BUFFER_SIZE];
int time_buffers_count = 0;

void add_time(struct time_buffer* time_buffer) {
    time_buffers[time_buffers_count].time = time_buffer->time;
    time_buffers[time_buffers_count].count = time_buffer->count;
    time_buffers_count++;
}

void print_time_buffer(int index) {
    if (index >= 0 && index < time_buffers_count) {
        printf("Time: %s, Count: %d\n", time_buffers[index].time, time_buffers[index].count);
    }
}

int main() {
    struct timeval now;
    gettimeofday(&now, NULL);

    struct time_buffer time_buffer = {
       .time = ctime(&now.tv_sec),
       .count = 1
    };
    add_time(&time_buffer);

    while (1) {
        gettimeofday(&now, NULL);

        struct time_buffer time_buffer = {
           .time = ctime(&now.tv_sec),
           .count = 1
        };
        add_time(&time_buffer);

        for (int i = 0; i < time_buffers_count; i++) {
            printf("Time: %s, Count: %d\n", time_buffers[i].time, time_buffers[i].count);
        }
    }

    return 0;
}