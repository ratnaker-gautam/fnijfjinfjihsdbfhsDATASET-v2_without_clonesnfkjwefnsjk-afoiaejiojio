//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAX_TEMPERATURES 100
#define INTERVAL 10

struct temperature {
    time_t timestamp;
    double value;
};

void main() {
    int i, j, count = 0;
    struct temperature temperatures[MAX_TEMPERATURES];
    struct timespec sleep_time;

    for (i = 0; i < MAX_TEMPERATURES; i++) {
        temperatures[i].timestamp = 0;
        temperatures[i].value = 0;
    }

    while (1) {
        printf("Enter temperature (0 to stop): ");
        scanf("%lf", &temperatures[count].value);

        if (temperatures[count].value == 0) {
            break;
        }

        gettimeofday(&temperatures[count].timestamp, NULL);
        count++;

        if (count >= MAX_TEMPERATURES) {
            count = 0;
        }

        for (i = 0; i < MAX_TEMPERATURES; i++) {
            if (temperatures[i].timestamp > 0) {
                printf("%lf at %ld\n", temperatures[i].value, temperatures[i].timestamp);
            }
        }

        sleep_time.tv_sec = INTERVAL;
        sleep_time.tv_nsec = 0;
        nanosleep(&sleep_time, NULL);
    }

    return 0;
}