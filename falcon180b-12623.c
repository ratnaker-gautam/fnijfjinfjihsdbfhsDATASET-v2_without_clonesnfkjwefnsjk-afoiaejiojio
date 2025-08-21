//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_ROOMS 5
#define NUM_THREADS 10

struct room {
    int x;
    int y;
    int status;
    pthread_mutex_t lock;
};

struct room rooms[NUM_ROOMS];

void init_rooms() {
    int i;
    for(i=0; i<NUM_ROOMS; i++) {
        rooms[i].x = i;
        rooms[i].y = i;
        rooms[i].status = 0;
        pthread_mutex_init(&rooms[i].lock, NULL);
    }
}

void *haunt_room(void *arg) {
    int room_num = *(int*) arg;
    int i;

    for(i=0; i<10; i++) {
        printf("Ghost #%d is haunting room (%d, %d)\n", i+1, room_num%NUM_ROOMS, room_num/NUM_ROOMS);
        sleep(1);
    }

    pthread_exit(0);
}

int main() {
    int i, j;
    pthread_t threads[NUM_THREADS];

    srand(time(NULL));

    init_rooms();

    for(i=0; i<NUM_THREADS; i++) {
        j = rand() % NUM_ROOMS;
        pthread_create(&threads[i], NULL, haunt_room, &j);
    }

    for(i=0; i<NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}