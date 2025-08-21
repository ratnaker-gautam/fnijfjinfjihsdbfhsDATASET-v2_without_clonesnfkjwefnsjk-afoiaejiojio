//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3

#define SECOND 1

sem_t mutex;
sem_t light;

void *traffic_light(void *arg)
{
    int *state = arg;

    while (1)
    {
        sem_wait(&light);

        switch (*state)
        {
            case RED_LIGHT:
                printf("Red light is on.\n");
                sleep(SECOND);
                *state = YELLOW_LIGHT;
                break;

            case YELLOW_LIGHT:
                printf("Yellow light is on.\n");
                sleep(SECOND);
                *state = GREEN_LIGHT;
                break;

            case GREEN_LIGHT:
                printf("Green light is on.\n");
                sleep(SECOND);
                *state = RED_LIGHT;
                break;
        }

        sem_post(&light);
    }

    return NULL;
}

int main()
{
    pthread_t thread_id;
    int state = RED_LIGHT;

    sem_init(&mutex, 0, 1);
    sem_init(&light, 0, 1);

    pthread_create(&thread_id, NULL, traffic_light, &state);

    while (1)
    {
        sem_wait(&mutex);

        printf("Press enter to change the light.\n");
        getchar();

        sem_post(&mutex);
    }

    return 0;
}