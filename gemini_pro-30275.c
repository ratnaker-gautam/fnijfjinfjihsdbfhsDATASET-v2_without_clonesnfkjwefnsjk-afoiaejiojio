//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: post-apocalyptic
#include <stdio.h>
#include <stdint.h>
#include <pthread.h>
#include <time.h>
#include <stdlib.h>

#define RED 1
#define YELLOW 2
#define GREEN 3
#define OFF 0

pthread_mutex_t lock;
pthread_cond_t cv;
int light_state = OFF;

void *car_thread(void *arg)
{
    printf("Car %d approaches the intersection.\n", (int)arg);
    pthread_mutex_lock(&lock);
    while (light_state != GREEN)
        pthread_cond_wait(&cv, &lock);
    printf("Car %d drives through the intersection.\n", (int)arg);
    pthread_mutex_unlock(&lock);
    return NULL;
}

void *traffic_controller_thread(void *arg)
{
    int i;
    while (1)
    {
        printf("Traffic light controller: changing light state to RED.\n");
        light_state = RED;
        printf("Traffic light controller: waiting for cars to clear the intersection.\n");
        sleep(5);
        pthread_mutex_lock(&lock);
        printf("Traffic light controller: changing light state to YELLOW.\n");
        light_state = YELLOW;
        sleep(2);
        printf("Traffic light controller: changing light state to GREEN.\n");
        light_state = GREEN;
        pthread_cond_broadcast(&cv);
        pthread_mutex_unlock(&lock);
        for (i = 0; i < 5; i++)
        {
            pthread_t car_id;
            pthread_create(&car_id, NULL, car_thread, (void *)i);
        }
        sleep(10);
    }
    return NULL;
}

int main()
{
    pthread_t traffic_controller_id;
    pthread_mutex_init(&lock, NULL);
    pthread_cond_init(&cv, NULL);
    pthread_create(&traffic_controller_id, NULL, traffic_controller_thread, NULL);
    pthread_join(traffic_controller_id, NULL);
    pthread_mutex_destroy(&lock);
    pthread_cond_destroy(&cv);
    return 0;
}