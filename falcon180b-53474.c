//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_CITIES 5
#define NUM_THREADS 5

struct city {
    int id;
    char name[20];
    int temperature;
    int humidity;
    int wind_speed;
};

struct city cities[NUM_CITIES] = {
    {1, "City 1", 20, 50, 5},
    {2, "City 2", 25, 60, 10},
    {3, "City 3", 15, 40, 7},
    {4, "City 4", 30, 70, 15},
    {5, "City 5", 10, 20, 3}
};

void *weather_thread(void *arg) {
    int city_id = *(int *) arg;
    struct city *city = &cities[city_id];

    srand(time(NULL));

    while (1) {
        city->temperature += rand() % 6 - 3;
        city->humidity += rand() % 6 - 3;
        city->wind_speed += rand() % 6 - 3;

        printf("City %d: Temperature = %d°C, Humidity = %d%%", city_id, city->temperature, city->humidity);
        fflush(stdout);

        sleep(5);
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, weather_thread, (void *) &i);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}