//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>

#define RED_LIGHT 0
#define GREEN_LIGHT 1
#define YELLOW_LIGHT 2

int current_light = RED_LIGHT;
pthread_mutex_t light_lock;

void *traffic_light_controller(void *arg)
{
    while (1)
    {
        pthread_mutex_lock(&light_lock);
        switch (current_light)
        {
        case RED_LIGHT:
            printf("Red light on\n");
            sleep(3);
            current_light = GREEN_LIGHT;
            break;
        case GREEN_LIGHT:
            printf("Green light on\n");
            sleep(5);
            current_light = YELLOW_LIGHT;
            break;
        case YELLOW_LIGHT:
            printf("Yellow light on\n");
            sleep(2);
            current_light = RED_LIGHT;
            break;
        }
        pthread_mutex_unlock(&light_lock);
    }

    return NULL;
}

int main()
{
    pthread_t thread;
    pthread_mutex_init(&light_lock, NULL);

    pthread_create(&thread, NULL, traffic_light_controller, NULL);

    while (1)
    {
        sleep(1);
    }

    return 0;
}