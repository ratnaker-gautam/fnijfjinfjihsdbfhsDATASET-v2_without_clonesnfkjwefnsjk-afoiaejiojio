//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

// Define the structure for the thread data
struct drone_data {
    int drone_id;
    int altitude;
    int direction;
    int speed;
};

// Define the function for the thread
void *drone_thread(void *data) {
    struct drone_data *drone = data;
    int i = 0;

    // Simulate a drone flight
    while (i < 10) {
        printf("Drone %d is flying at an altitude of %d meters, moving %s at a speed of %d km/h.\n", drone->drone_id, drone->altitude, drone->direction == 1? "forward" : "backward", drone->speed);
        sleep(1);
        i++;
    }

    // Exit the thread
    pthread_exit(0);
}

int main() {
    pthread_t thread_id[3];
    struct drone_data drone1, drone2, drone3;

    // Initialize the drone data
    drone1.drone_id = 1;
    drone1.altitude = 100;
    drone1.direction = 1;
    drone1.speed = 20;

    drone2.drone_id = 2;
    drone2.altitude = 200;
    drone2.direction = -1;
    drone2.speed = 30;

    drone3.drone_id = 3;
    drone3.altitude = 300;
    drone3.direction = 1;
    drone3.speed = 40;

    // Create the threads
    pthread_create(&thread_id[0], NULL, drone_thread, &drone1);
    pthread_create(&thread_id[1], NULL, drone_thread, &drone2);
    pthread_create(&thread_id[2], NULL, drone_thread, &drone3);

    // Join the threads
    for (int i = 0; i < 3; i++) {
        pthread_join(thread_id[i], NULL);
    }

    return 0;
}