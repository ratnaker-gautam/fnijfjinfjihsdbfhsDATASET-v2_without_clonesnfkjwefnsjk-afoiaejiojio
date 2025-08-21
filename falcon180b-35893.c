//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define NUM_CITIES 5
#define NUM_THREADS 5
#define MAX_TEMP 100
#define MIN_TEMP 0
#define TEMP_RANGE (MAX_TEMP - MIN_TEMP)

struct city {
    char name[50];
    int temp;
};

struct city cities[NUM_CITIES] = {
    {"New York", 70},
    {"Los Angeles", 80},
    {"Chicago", 60},
    {"Houston", 90},
    {"Miami", 85}
};

void *update_temp(void *arg)
{
    int city_id = *(int *) arg;
    int temp_change = rand() % 10 - 5; // Randomly change temperature between -5 and 5 degrees

    cities[city_id].temp += temp_change;
    if (cities[city_id].temp < MIN_TEMP) {
        cities[city_id].temp = MIN_TEMP;
    } else if (cities[city_id].temp > MAX_TEMP) {
        cities[city_id].temp = MAX_TEMP;
    }
}

int main()
{
    pthread_t threads[NUM_THREADS];
    int i;

    // Create threads for each city
    for (i = 0; i < NUM_CITIES; i++) {
        pthread_create(&threads[i], NULL, update_temp, &i);
    }

    // Wait for threads to finish
    for (i = 0; i < NUM_CITIES; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print final temperatures
    printf("Final temperatures:\n");
    for (i = 0; i < NUM_CITIES; i++) {
        printf("%s: %d degrees\n", cities[i].name, cities[i].temp);
    }

    return 0;
}