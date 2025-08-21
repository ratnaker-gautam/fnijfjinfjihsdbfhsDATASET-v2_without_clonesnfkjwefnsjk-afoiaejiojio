//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <math.h>

// Drone control functions
void drone_takeoff() {
    printf("Drone taking off...\n");
    sleep(2); // Wait for 2 seconds
}

void drone_land() {
    printf("Drone landing...\n");
    sleep(2); // Wait for 2 seconds
}

void drone_move_forward() {
    printf("Drone moving forward...\n");
    sleep(2); // Wait for 2 seconds
}

void drone_move_backward() {
    printf("Drone moving backward...\n");
    sleep(2); // Wait for 2 seconds
}

void drone_move_left() {
    printf("Drone moving left...\n");
    sleep(2); // Wait for 2 seconds
}

void drone_move_right() {
    printf("Drone moving right...\n");
    sleep(2); // Wait for 2 seconds
}

// Thread functions
void *thread_func(void *arg) {
    char *command = (char *) arg;
    if (strcmp(command, "takeoff") == 0) {
        drone_takeoff();
    } else if (strcmp(command, "land") == 0) {
        drone_land();
    } else if (strcmp(command, "forward") == 0) {
        drone_move_forward();
    } else if (strcmp(command, "backward") == 0) {
        drone_move_backward();
    } else if (strcmp(command, "left") == 0) {
        drone_move_left();
    } else if (strcmp(command, "right") == 0) {
        drone_move_right();
    }
    return NULL;
}

int main() {
    pthread_t thread_id[6];
    char *command[6] = {"takeoff", "land", "forward", "backward", "left", "right"};

    // Create threads
    for (int i = 0; i < 6; i++) {
        pthread_create(&thread_id[i], NULL, thread_func, (void *) command[i]);
        sleep(1); // Wait for 1 second before creating next thread
    }

    // Join threads
    for (int i = 0; i < 6; i++) {
        pthread_join(thread_id[i], NULL);
    }

    return 0;
}