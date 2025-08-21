//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 10
#define MAX_CLOUDS 100
#define MAX_RAIN 10

typedef struct {
    int id;
    int speed;
    int direction;
    int x;
    int y;
    int rain;
} cloud_t;

cloud_t clouds[MAX_CLOUDS];

void *update_cloud(void *param) {
    int id = *(int *) param;
    cloud_t *cloud = &clouds[id];

    while (1) {
        usleep(100000); // 100ms

        cloud->x += cloud->speed * cloud->direction;
        if (cloud->x < 0 || cloud->x >= 100) {
            cloud->direction = -cloud->direction;
        }

        if (cloud->rain > 0) {
            printf("Thread %d rains at (%d, %d)\n", id, cloud->x, cloud->y);
            cloud->rain--;
        }

        if (cloud->rain == 0) {
            pthread_exit(0);
        }
    }

    return NULL;
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < NUM_THREADS; i++) {
        clouds[i].id = i;
        clouds[i].speed = rand() % 5 + 1;
        clouds[i].direction = rand() % 2? 1 : -1;
        clouds[i].x = rand() % 100;
        clouds[i].y = rand() % 100;
        clouds[i].rain = rand() % MAX_RAIN + 1;

        pthread_t thread_id;
        pthread_create(&thread_id, NULL, update_cloud, &i);
    }

    while (1) {
        usleep(1000000); // 1s
    }

    return 0;
}