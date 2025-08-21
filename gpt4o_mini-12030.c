//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <math.h>

#define NUM_THREADS 3
#define PI 3.14159265358979323846

// Robot structure to hold its position and status
typedef struct {
    float x;
    float y;
    float angle; // Angle in radians
    pthread_mutex_t lock; // Mutex for thread safety
} Robot;

// Function prototypes
void* move_forward(void* arg);
void* rotate(void* arg);
void* display_position(void* arg);

// Function to initialize the robot
void init_robot(Robot* robot) {
    robot->x = 0.0;
    robot->y = 0.0;
    robot->angle = 0.0; // Facing right (0 rad)
    pthread_mutex_init(&(robot->lock), NULL);
}

// Function to move forward by a given distance
void move_robot(Robot* robot, float distance) {
    pthread_mutex_lock(&(robot->lock));
    
    robot->x += distance * cos(robot->angle);
    robot->y += distance * sin(robot->angle);

    printf("Robot moved to (%.2f, %.2f)\n", robot->x, robot->y);
    
    pthread_mutex_unlock(&(robot->lock));
}

// Function to rotate robot by a given angle
void rotate_robot(Robot* robot, float angle) {
    pthread_mutex_lock(&(robot->lock));

    robot->angle += angle;
    robot->angle = fmod(robot->angle, 2 * PI); // Keep angle within [0, 2π)
    
    printf("Robot rotated to angle: %.2f rad\n", robot->angle);
    
    pthread_mutex_unlock(&(robot->lock));
}

// Thread function to move forward
void* move_forward(void* arg) {
    Robot* robot = (Robot*)arg;
    
    for (int i = 0; i < 10; i++) {
        move_robot(robot, 1.0); // Move forward by 1 unit
        sleep(1);
    }
    return NULL;
}

// Thread function to rotate
void* rotate(void* arg) {
    Robot* robot = (Robot*)arg;
    
    for (int i = 0; i < 10; i++) {
        rotate_robot(robot, PI / 8); // Rotate by 22.5 degrees
        sleep(2);
    }
    return NULL;
}

// Thread function to display position
void* display_position(void* arg) {
    Robot* robot = (Robot*)arg;

    for (int i = 0; i < 20; i++) {
        pthread_mutex_lock(&(robot->lock));
        printf("Current Position: (%.2f, %.2f), Angle: %.2f rad\n", robot->x, robot->y, robot->angle);
        pthread_mutex_unlock(&(robot->lock));
        sleep(1);
    }
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    Robot robot;

    // Initialize the robot
    init_robot(&robot);

    // Create threads for moving, rotating and displaying the position
    pthread_create(&threads[0], NULL, move_forward, (void*)&robot);
    pthread_create(&threads[1], NULL, rotate, (void*)&robot);
    pthread_create(&threads[2], NULL, display_position, (void*)&robot);

    // Join threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Cleanup
    pthread_mutex_destroy(&(robot.lock));

    return 0;
}