//Falcon-180B DATASET v1.0 Category: Image Classification system ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_THREADS 10
#define IMAGE_SIZE 100
#define CLASS_COUNT 5

typedef struct {
    int id;
    char name[20];
    int accuracy;
} ImageClass;

ImageClass images[CLASS_COUNT] = {
    {0, "Cat", 80},
    {1, "Dog", 90},
    {2, "Bird", 70},
    {3, "Car", 85},
    {4, "Person", 95}
};

void *classifyImage(void *param) {
    int id = *((int *) param);
    int i;
    int maxAccuracy = 0;
    int maxIndex = -1;

    for (i = 0; i < CLASS_COUNT; i++) {
        if (images[i].accuracy >= maxAccuracy) {
            maxAccuracy = images[i].accuracy;
            maxIndex = i;
        }
    }

    printf("Thread %d classified image as %s with accuracy %d\n", id, images[maxIndex].name, maxAccuracy);

    return NULL;
}

int main() {
    int i;
    pthread_t threads[MAX_THREADS];

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, classifyImage, (void *) &i);
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}