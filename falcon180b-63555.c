//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 4

struct thread_data {
    int thread_id;
    int planet_id;
    char planet_name[20];
};

void *travel_to_planet(void *arg) {
    struct thread_data *data = (struct thread_data *) arg;
    int i;

    printf("Thread %d traveling to planet %s...\n", data->thread_id, data->planet_name);

    for (i = 0; i < 10; i++) {
        printf("Thread %d is %d light years away from planet %s.\n", data->thread_id, 10 - i, data->planet_name);
        sleep(1);
    }

    printf("Thread %d has landed on planet %s.\n", data->thread_id, data->planet_name);
    pthread_exit(0);
}

int main() {
    pthread_t threads[NUM_THREADS];
    int i, rc;
    struct thread_data data[NUM_THREADS];

    srand(time(NULL));

    for (i = 0; i < NUM_THREADS; i++) {
        data[i].thread_id = i + 1;
        data[i].planet_id = rand() % 5;

        switch (data[i].planet_id) {
            case 0:
                strcpy(data[i].planet_name, "Mercury");
                break;
            case 1:
                strcpy(data[i].planet_name, "Venus");
                break;
            case 2:
                strcpy(data[i].planet_name, "Earth");
                break;
            case 3:
                strcpy(data[i].planet_name, "Mars");
                break;
            case 4:
                strcpy(data[i].planet_name, "Jupiter");
                break;
            default:
                strcpy(data[i].planet_name, "Unknown Planet");
                break;
        }

        rc = pthread_create(&threads[i], NULL, travel_to_planet, (void *) &data[i]);

        if (rc) {
            printf("Error: unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("All threads have returned.\n");
    return 0;
}