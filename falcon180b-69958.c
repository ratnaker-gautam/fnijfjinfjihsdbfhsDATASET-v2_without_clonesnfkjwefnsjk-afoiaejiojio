//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: Alan Turing
#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<semaphore.h>
#include<pthread.h>

//Defining the names and values of the semaphores
sem_t red;
sem_t green;
sem_t yellow;

//Defining the names and values of the threads
pthread_t thread_red;
pthread_t thread_green;
pthread_t thread_yellow;

//Defining the function prototypes
void *red_light(void *param);
void *green_light(void *param);
void *yellow_light(void *param);

//Defining the main function
int main()
{
    //Creating the semaphores
    sem_init(&red, 0, 0);
    sem_init(&green, 0, 0);
    sem_init(&yellow, 0, 0);

    //Creating the threads
    pthread_create(&thread_red, NULL, red_light, NULL);
    pthread_create(&thread_green, NULL, green_light, NULL);
    pthread_create(&thread_yellow, NULL, yellow_light, NULL);

    //Joining the threads
    pthread_join(thread_red, NULL);
    pthread_join(thread_green, NULL);
    pthread_join(thread_yellow, NULL);

    return 0;
}

//Defining the red light function
void *red_light(void *param)
{
    int i;
    for(i=0; i<5; i++)
    {
        printf("The red light is on\n");
        sem_post(&red);
        sem_wait(&green);
        sem_wait(&yellow);
    }
    return NULL;
}

//Defining the green light function
void *green_light(void *param)
{
    int i;
    for(i=0; i<5; i++)
    {
        printf("The green light is on\n");
        sem_post(&green);
        sem_wait(&red);
        sem_wait(&yellow);
    }
    return NULL;
}

//Defining the yellow light function
void *yellow_light(void *param)
{
    int i;
    for(i=0; i<5; i++)
    {
        printf("The yellow light is on\n");
        sem_post(&yellow);
        sem_wait(&red);
        sem_wait(&green);
    }
    return NULL;
}