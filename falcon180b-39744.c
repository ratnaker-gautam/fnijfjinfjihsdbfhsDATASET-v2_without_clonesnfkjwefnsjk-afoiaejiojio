//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_CITIES 5
#define MAX_TEMP 40
#define MIN_TEMP -10

struct city {
    char name[20];
    int temperature;
    pthread_t thread_id;
};

void *simulate_weather(void *param) {
    struct city *city = (struct city *)param;
    srand(time(NULL) + city->thread_id);

    for (int i = 0; i < 24; i++) {
        int temp_change = rand() % 6 - 3;
        city->temperature += temp_change;
        if (city->temperature > MAX_TEMP) {
            city->temperature = MAX_TEMP;
        } else if (city->temperature < MIN_TEMP) {
            city->temperature = MIN_TEMP;
        }

        printf("City: %s, Temperature: %d\n", city->name, city->temperature);
        sleep(1);
    }

    return NULL;
}

int main() {
    struct city cities[NUM_CITIES] = {
        {"New York", 20},
        {"Los Angeles", 30},
        {"Chicago", 15},
        {"Houston", 25},
        {"Seattle", 18}
    };

    pthread_t threads[NUM_CITIES];

    for (int i = 0; i < NUM_CITIES; i++) {
        pthread_create(&threads[i], NULL, simulate_weather, &cities[i]);
    }

    for (int i = 0; i < NUM_CITIES; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}