//Falcon2-11B DATASET v1.0 Category: Smart home light control ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <pthread.h>
#include <time.h>
#include <signal.h>

#define NUM_LIGHTS 3

void* light_controller(void* arg) {
    int light_num = *(int*)arg;
    int on_time = 30;
    int off_time = 60;
    char light_state[2] = {0};

    while (1) {
        printf("Light %d: ", light_num);
        if (read(0, light_state, 2) == 2) {
            if (light_state[0] == '1') {
                printf("ON\n");
                sleep(on_time);
            } else {
                printf("OFF\n");
                sleep(off_time);
            }
        }
    }
    return NULL;
}

int main() {
    int light_numbers[NUM_LIGHTS] = {1, 2, 3};
    int i;

    pthread_t threads[NUM_LIGHTS];
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_JOINABLE);

    for (i = 0; i < NUM_LIGHTS; i++) {
        pthread_create(&threads[i], &attr, light_controller, &light_numbers[i]);
    }

    for (i = 0; i < NUM_LIGHTS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}