//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define RED_LIGHT_DURATION 30 //seconds
#define YELLOW_LIGHT_DURATION 5 //seconds
#define GREEN_LIGHT_DURATION 40 //seconds
#define TOTAL_LIGHTS 4

int light_status[TOTAL_LIGHTS] = {0};
int current_light = 0;

void* traffic_light_controller(void* arg) {
    int* light_id = (int*) arg;
    while(1) {
        switch(*light_id) {
            case 0:
                light_status[current_light] = 0;
                printf("Light %d is red\n", current_light+1);
                sleep(RED_LIGHT_DURATION);
                light_status[current_light] = 1;
                printf("Light %d is yellow\n", current_light+1);
                sleep(YELLOW_LIGHT_DURATION);
                light_status[current_light] = 2;
                printf("Light %d is green\n", current_light+1);
                sleep(GREEN_LIGHT_DURATION);
                current_light = (current_light+1)%TOTAL_LIGHTS;
                break;
            case 1:
                light_status[current_light] = 2;
                printf("Light %d is green\n", current_light+1);
                sleep(GREEN_LIGHT_DURATION);
                light_status[current_light] = 1;
                printf("Light %d is yellow\n", current_light+1);
                sleep(YELLOW_LIGHT_DURATION);
                light_status[current_light] = 0;
                printf("Light %d is red\n", current_light+1);
                sleep(RED_LIGHT_DURATION);
                current_light = (current_light+1)%TOTAL_LIGHTS;
                break;
            default:
                printf("Invalid light id\n");
        }
    }
    return NULL;
}

int main() {
    pthread_t thread_id[2];
    int light_id[2] = {0, 1};
    int i;

    for(i=0; i<2; i++) {
        pthread_create(&thread_id[i], NULL, traffic_light_controller, (void*)&light_id[i]);
    }

    for(i=0; i<2; i++) {
        pthread_join(thread_id[i], NULL);
    }

    return 0;
}