//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: invasive
#include <stdio.h>
#include <unistd.h>
#include <pthread.h>

#define PED_REQ 0
#define PED_WALK 1
#define CAR_VERT 2
#define CAR_HORZ 3

int state = PED_REQ;
pthread_mutex_t state_mutex;

void *car_vert(void *arg) {
    while (1) {
        pthread_mutex_lock(&state_mutex);
        if (state == PED_REQ) {
            printf("CAR_VERT: Waiting for pedestrian to cross\n");
            pthread_mutex_unlock(&state_mutex);
            sleep(1);
        } else if (state == CAR_VERT) {
            printf("CAR_VERT: Driving through intersection\n");
            pthread_mutex_unlock(&state_mutex);
            sleep(2);
        } else {
            printf("CAR_VERT: Waiting for green light\n");
            pthread_mutex_unlock(&state_mutex);
            sleep(1);
        }
    }
    return NULL;
}

void *car_horiz(void *arg) {
    while (1) {
        pthread_mutex_lock(&state_mutex);
        if (state == PED_REQ) {
            printf("CAR_HORZ: Waiting for pedestrian to cross\n");
            pthread_mutex_unlock(&state_mutex);
            sleep(1);
        } else if (state == CAR_HORZ) {
            printf("CAR_HORZ: Driving through intersection\n");
            pthread_mutex_unlock(&state_mutex);
            sleep(2);
        } else {
            printf("CAR_HORZ: Waiting for green light\n");
            pthread_mutex_unlock(&state_mutex);
            sleep(1);
        }
    }
    return NULL;
}

void *pedestrian(void *arg) {
    while (1) {
        pthread_mutex_lock(&state_mutex);
        if (state == PED_REQ) {
            printf("PEDESTRIAN: Requesting to cross\n");
            state = PED_WALK;
            pthread_mutex_unlock(&state_mutex);
            sleep(1);
        } else if (state == PED_WALK) {
            printf("PEDESTRIAN: Crossing intersection\n");
            state = CAR_VERT;
            pthread_mutex_unlock(&state_mutex);
            sleep(2);
        } else {
            printf("PEDESTRIAN: Waiting for walk signal\n");
            pthread_mutex_unlock(&state_mutex);
            sleep(1);
        }
    }
    return NULL;
}

int main() {
    pthread_t car_vert_thread, car_horiz_thread, pedestrian_thread;

    pthread_create(&car_vert_thread, NULL, car_vert, NULL);
    pthread_create(&car_horiz_thread, NULL, car_horiz, NULL);
    pthread_create(&pedestrian_thread, NULL, pedestrian, NULL);

    pthread_join(car_vert_thread, NULL);
    pthread_join(car_horiz_thread, NULL);
    pthread_join(pedestrian_thread, NULL);

    return 0;
}