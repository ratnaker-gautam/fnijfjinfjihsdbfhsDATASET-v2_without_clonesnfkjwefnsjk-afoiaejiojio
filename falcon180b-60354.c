//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <sys/time.h>
#include <pthread.h>

#define RED_LIGHT "red\n"
#define YELLOW_LIGHT "yellow\n"
#define GREEN_LIGHT "green\n"

#define RED_LIGHT_TIME 10
#define YELLOW_LIGHT_TIME 5
#define GREEN_LIGHT_TIME 15

int light_state = RED_LIGHT_TIME;

void *traffic_light(void *arg) {
    while (1) {
        usleep(1000000);
        printf("%s", light_state);
        if (light_state == RED_LIGHT_TIME) {
            light_state = YELLOW_LIGHT_TIME;
            continue;
        } else if (light_state == YELLOW_LIGHT_TIME) {
            light_state = GREEN_LIGHT_TIME;
            continue;
        } else if (light_state == GREEN_LIGHT_TIME) {
            light_state = RED_LIGHT_TIME;
            continue;
        }
    }
    return NULL;
}

int main() {
    pthread_t thread_id;

    if (pthread_create(&thread_id, NULL, traffic_light, NULL)) {
        printf("Error creating thread\n");
        exit(1);
    }

    while (1) {
        usleep(1000000);
        printf("%s", light_state);
    }

    return 0;
}