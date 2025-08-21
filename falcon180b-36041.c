//Falcon-180B DATASET v1.0 Category: Hotel Management System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_ROOMS 10
#define NUM_THREADS 5

int room_status[NUM_ROOMS] = {0};
int bookings[NUM_ROOMS][NUM_THREADS] = {{0}};

pthread_mutex_t room_mutex[NUM_ROOMS] = {PTHREAD_MUTEX_INITIALIZER};

void *book_room(void *arg) {
    int room_num = *((int *) arg);

    pthread_mutex_lock(&room_mutex[room_num]);
    for (int i = 0; i < NUM_THREADS; i++) {
        if (bookings[room_num][i] == 0) {
            bookings[room_num][i] = 1;
            printf("Thread %d booked room %d\n", i, room_num);
            break;
        }
    }
    pthread_mutex_unlock(&room_mutex[room_num]);

    return NULL;
}

int main() {
    int i, j;

    for (i = 0; i < NUM_ROOMS; i++) {
        pthread_mutex_init(&room_mutex[i], NULL);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        for (j = 0; j < NUM_ROOMS; j++) {
            bookings[j][i] = 0;
        }
    }

    pthread_t threads[NUM_THREADS];

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, book_room, (void *) &i);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}