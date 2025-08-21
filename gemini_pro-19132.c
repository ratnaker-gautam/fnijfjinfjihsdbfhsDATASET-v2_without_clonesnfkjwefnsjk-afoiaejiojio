//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <time.h>
#include <pthread.h>
#include <semaphore.h>

#define NUM_TRAFFIC_LIGHTS 3
#define MAX_CARS_PER_LIGHT 5
#define MAX_TIME_PER_LIGHT 10
#define MIN_TIME_PER_LIGHT 5
typedef struct
{
    pthread_t tid;
    int id;
    sem_t sem;
    bool is_green;
    int time_left;
    int num_cars_waiting;
} traffic_light_t;
traffic_light_t traffic_lights[NUM_TRAFFIC_LIGHTS];
pthread_mutex_t lock;
sem_t global_sem;
void *traffic_light_controller(void *arg)
{
    traffic_light_t *light = (traffic_light_t *)arg;
    while (true)
    {
        sem_wait(&global_sem);
        pthread_mutex_lock(&lock);
        if (!light->is_green && light->num_cars_waiting > 0)
        {
            light->is_green = true;
            light->time_left = rand() % (MAX_TIME_PER_LIGHT - MIN_TIME_PER_LIGHT + 1) + MIN_TIME_PER_LIGHT;
        }
        else if (light->is_green && light->time_left > 0)
        {
            light->time_left--;
        }
        else
        {
            light->is_green = false;
            light->time_left = 0;
        }
        sem_post(&light->sem);
        pthread_mutex_unlock(&lock);
    }
    return NULL;
}
void *car(void *arg)
{
    traffic_light_t *light = (traffic_light_t *)arg;
    int id = rand() % 100;
    while (true)
    {
        sleep(rand() % 5);
        sem_wait(&global_sem);
        sem_wait(&light->sem);
        pthread_mutex_lock(&lock);
        if (light->is_green)
        {
            if (light->num_cars_waiting < MAX_CARS_PER_LIGHT)
            {
                printf("Car %d entered traffic light %d\n", id, light->id);
                light->num_cars_waiting++;
            }
            else
            {
                printf("Car %d couldn't enter traffic light %d because it was full\n", id, light->id);
            }
        }
        else
        {
            printf("Car %d waited at traffic light %d\n", id, light->id);
        }
        sem_post(&light->sem);
        pthread_mutex_unlock(&lock);
        sem_post(&global_sem);
        sleep(rand() % 10);
    }
    return NULL;
}
int main()
{
    srand(time(NULL));
    sem_init(&global_sem, 0, 1);
    pthread_mutex_init(&lock, NULL);
    for (int i = 0; i < NUM_TRAFFIC_LIGHTS; i++)
    {
        traffic_lights[i].id = i;
        sem_init(&traffic_lights[i].sem, 0, 1);
        pthread_create(&traffic_lights[i].tid, NULL, traffic_light_controller, &traffic_lights[i]);
    }
    for (int i = 0; i < NUM_TRAFFIC_LIGHTS * 10; i++)
    {
        pthread_t tid;
        pthread_create(&tid, NULL, car, &traffic_lights[rand() % NUM_TRAFFIC_LIGHTS]);
    }
    while (true)
    {
        sleep(1);
        for (int i = 0; i < NUM_TRAFFIC_LIGHTS; i++)
        {
            sem_wait(&traffic_lights[i].sem);
            printf("Traffic light %d: %s, time left: %d, cars waiting: %d\n",
                   traffic_lights[i].id,
                   traffic_lights[i].is_green ? "Green" : "Red",
                   traffic_lights[i].time_left,
                   traffic_lights[i].num_cars_waiting);
            sem_post(&traffic_lights[i].sem);
        }
    }
    return 0;
}