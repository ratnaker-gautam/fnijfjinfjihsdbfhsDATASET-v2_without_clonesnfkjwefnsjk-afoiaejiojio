//Falcon-180B DATASET v1.0 Category: Hotel Management System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_ROOMS 10
#define NUM_THREADS 5
#define MAX_GUESTS 4

typedef struct {
    int id;
    char name[30];
    int num_guests;
    int room_id;
    int is_checked_in;
} Guest;

typedef struct {
    int id;
    int is_available;
    Guest guest;
} Room;

Room rooms[NUM_ROOMS];
pthread_mutex_t room_mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t guest_cond = PTHREAD_COND_INITIALIZER;

void *guest_thread(void *arg) {
    Guest *guest = (Guest *) arg;
    int i;

    for (i = 0; i < NUM_ROOMS; i++) {
        pthread_mutex_lock(&room_mutex);
        if (rooms[i].is_available) {
            rooms[i].is_available = 0;
            rooms[i].guest = *guest;
            printf("Guest %s checked into room %d\n", guest->name, i+1);
            break;
        }
        pthread_mutex_unlock(&room_mutex);
    }

    pthread_mutex_lock(&room_mutex);
    guest->room_id = i+1;
    guest->is_checked_in = 1;
    pthread_mutex_unlock(&room_mutex);

    return NULL;
}

int main() {
    int i;
    pthread_t threads[NUM_THREADS];

    for (i = 0; i < NUM_ROOMS; i++) {
        rooms[i].is_available = 1;
    }

    for (i = 0; i < NUM_THREADS; i++) {
        Guest guest = {i+1, "Guest ", 1, 0, 0};
        pthread_create(&threads[i], NULL, guest_thread, &guest);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}