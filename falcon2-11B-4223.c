//Falcon2-11B DATASET v1.0 Category: Traffic Light Controller ; Style: grateful
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>

#define RED 1
#define YELLOW 2
#define GREEN 3

typedef struct {
    int state;
    int duration;
    int phase;
} traffic_light;

traffic_light lights[3] = {
    {RED, 10, 0},
    {YELLOW, 3, 1},
    {GREEN, 10, 2}
};

void* run_light(void* arg) {
    traffic_light* light = (traffic_light*) arg;
    for (int i = 0; i < light->duration; i++) {
        if (light->phase == 0) {
            printf("RED\n");
            usleep(100000);
            light->phase = 1;
        } else if (light->phase == 1) {
            printf("YELLOW\n");
            usleep(100000);
            light->phase = 2;
        } else {
            printf("GREEN\n");
            usleep(100000);
            light->phase = 0;
        }
    }
    return NULL;
}

int main() {
    pthread_t threads[3];
    int i;
    for (i = 0; i < 3; i++) {
        traffic_light* light = &lights[i];
        pthread_create(&threads[i], NULL, run_light, (void*) light);
    }
    for (i = 0; i < 3; i++) {
        pthread_join(threads[i], NULL);
    }
    return 0;
}