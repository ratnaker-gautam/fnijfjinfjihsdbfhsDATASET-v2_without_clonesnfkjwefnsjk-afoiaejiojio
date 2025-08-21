//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_ROOMS 5
#define NUM_SWITCHES 3

int room_state[NUM_ROOMS][NUM_SWITCHES];

void *room_thread(void *param) {
    int room_num = *(int *)param;
    int i;

    for (i = 0; i < NUM_SWITCHES; i++) {
        room_state[room_num][i] = 0;
    }

    while (1) {
        sleep(1);

        if (room_state[room_num][0] == 1) {
            room_state[room_num][0] = 0;
            room_state[room_num][1] = 1;
        } else if (room_state[room_num][1] == 1) {
            room_state[room_num][1] = 0;
            room_state[room_num][2] = 1;
        } else if (room_state[room_num][2] == 1) {
            room_state[room_num][2] = 0;
            room_state[room_num][0] = 1;
        }
    }
}

int main() {
    int i, j;

    for (i = 0; i < NUM_ROOMS; i++) {
        for (j = 0; j < NUM_SWITCHES; j++) {
            room_state[i][j] = 0;
        }
    }

    pthread_t threads[NUM_ROOMS];

    for (i = 0; i < NUM_ROOMS; i++) {
        pthread_create(&threads[i], NULL, room_thread, (void *)&i);
    }

    for (i = 0; i < NUM_ROOMS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}