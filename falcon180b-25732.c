//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/time.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define RED_LIGHT 0
#define GREEN_LIGHT 1
#define YELLOW_LIGHT 2
#define LIGHT_DELAY 5

int light_state = RED_LIGHT;
int light_delay = LIGHT_DELAY;

void *change_light(void *arg)
{
    while (1)
    {
        if (light_state == RED_LIGHT)
        {
            light_state = GREEN_LIGHT;
        }
        else if (light_state == GREEN_LIGHT)
        {
            light_state = YELLOW_LIGHT;
        }
        else if (light_state == YELLOW_LIGHT)
        {
            light_state = RED_LIGHT;
        }

        usleep(light_delay * 1000000);
    }

    return NULL;
}

int main()
{
    pthread_t thread_id;
    int ret;

    ret = pthread_create(&thread_id, NULL, change_light, NULL);
    if (ret!= 0)
    {
        printf("Error: pthread_create failed\n");
        exit(1);
    }

    while (1)
    {
        printf("Current light state: %d\n", light_state);
        usleep(1000000);
    }

    return 0;
}