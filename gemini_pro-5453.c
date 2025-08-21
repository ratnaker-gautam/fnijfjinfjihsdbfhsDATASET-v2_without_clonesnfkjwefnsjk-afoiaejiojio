//GEMINI-pro DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 3

// The shared data structure for the car
typedef struct {
    double speed;
    double steering_angle;
    int running;
} car_t;

// The thread functions
void *drive_thread(void *arg);
void *steer_thread(void *arg);
void *control_thread(void *arg);

// The main function
int main() {
    // Initialize the shared data structure
    car_t car = {0.0, 0.0, 1};

    // Create the threads
    pthread_t drive_thread_id, steer_thread_id, control_thread_id;
    pthread_create(&drive_thread_id, NULL, drive_thread, &car);
    pthread_create(&steer_thread_id, NULL, steer_thread, &car);
    pthread_create(&control_thread_id, NULL, control_thread, &car);

    // Wait for the threads to finish
    pthread_join(drive_thread_id, NULL);
    pthread_join(steer_thread_id, NULL);
    pthread_join(control_thread_id, NULL);

    return 0;
}

// The drive thread function
void *drive_thread(void *arg) {
    car_t *car = (car_t *)arg;

    while (car->running) {
        // Simulate driving the car
        car->speed += 0.1;
        if (car->speed > 10.0) {
            car->speed = 10.0;
        }

        // Sleep for a bit
        usleep(100000);
    }

    return NULL;
}

// The steer thread function
void *steer_thread(void *arg) {
    car_t *car = (car_t *)arg;

    while (car->running) {
        // Simulate steering the car
        car->steering_angle += 0.1;
        if (car->steering_angle > 30.0) {
            car->steering_angle = 30.0;
        } else if (car->steering_angle < -30.0) {
            car->steering_angle = -30.0;
        }

        // Sleep for a bit
        usleep(100000);
    }

    return NULL;
}

// The control thread function
void *control_thread(void *arg) {
    car_t *car = (car_t *)arg;

    while (car->running) {
        // Simulate the user input
        char input = getchar();

        switch (input) {
            case 'w':
                // Accelerate
                car->speed += 1.0;
                break;
            case 's':
                // Decelerate
                car->speed -= 1.0;
                break;
            case 'a':
                // Turn left
                car->steering_angle -= 1.0;
                break;
            case 'd':
                // Turn right
                car->steering_angle += 1.0;
                break;
            case 'q':
                // Quit
                car->running = 0;
                break;
        }

        // Sleep for a bit
        usleep(100000);
    }

    return NULL;
}