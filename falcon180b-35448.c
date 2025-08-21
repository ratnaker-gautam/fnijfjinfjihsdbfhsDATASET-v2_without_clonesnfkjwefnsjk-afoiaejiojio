//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <math.h>

#define PI 3.14159265358979323846

struct{
    double x,y;
}position;

struct{
    int left,right;
}wheel_speed;

pthread_mutex_t mutex;

void *move(void *arg)
{
    while(1)
    {
        pthread_mutex_lock(&mutex);
        double angle = atan2(position.y - 50, position.x - 50);
        double distance = sqrt(pow(position.x - 50, 2) + pow(position.y - 50, 2));
        if(distance < 20)
        {
            wheel_speed.left = 0;
            wheel_speed.right = 0;
        }
        else if(angle < -0.3)
        {
            wheel_speed.left = 0;
            wheel_speed.right = 50;
        }
        else if(angle > 0.3)
        {
            wheel_speed.left = 50;
            wheel_speed.right = 0;
        }
        else
        {
            wheel_speed.left = 50;
            wheel_speed.right = 50;
        }
        pthread_mutex_unlock(&mutex);
        usleep(100000);
    }
}

int main()
{
    pthread_t thread_id;
    int rc;

    position.x = 0;
    position.y = 0;

    pthread_mutex_init(&mutex, NULL);

    rc = pthread_create(&thread_id, NULL, move, NULL);

    if (rc)
    {
        printf("Error:unable to create thread, %d\n", rc);
        exit(1);
    }

    printf("Thread ID is %lu\n",(unsigned long)thread_id);

    pthread_join(thread_id, NULL);

    return 0;
}