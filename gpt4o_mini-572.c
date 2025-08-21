//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>

#define MAX_SPEED 10
#define MIN_SPEED 1

typedef struct {
    int x;
    int y;
    int speed;
    pthread_mutex_t lock;
} Robot;

void* move_robot(void* arg) {
    Robot* robot = (Robot*)arg;
    
    while (1) {
        pthread_mutex_lock(&robot->lock);
        
        int move_x = (rand() % robot->speed) - (robot->speed / 2);
        int move_y = (rand() % robot->speed) - (robot->speed / 2);

        robot->x += move_x;
        robot->y += move_y;

        printf("Robot moved to position (%d, %d) at speed %d\n", robot->x, robot->y, robot->speed);

        pthread_mutex_unlock(&robot->lock);
        
        sleep(1);
    }
    
    return NULL;
}

void* change_speed(void* arg) {
    Robot* robot = (Robot*)arg;
    
    while (1) {
        pthread_mutex_lock(&robot->lock);
        
        int new_speed = rand() % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED;
        robot->speed = new_speed;

        printf("Robot speed changed to %d\n", robot->speed);
        
        pthread_mutex_unlock(&robot->lock);
        
        sleep(rand() % 5 + 1);  // Change speed every 1 to 5 seconds
    }
    
    return NULL;
}

void initialize_robot(Robot* robot) {
    robot->x = 0;
    robot->y = 0;
    robot->speed = 1;  // Starting speed
    pthread_mutex_init(&robot->lock, NULL);
}

void cleanup_robot(Robot* robot) {
    pthread_mutex_destroy(&robot->lock);
}

int main() {
    srand(time(NULL));
    
    Robot robot;
    initialize_robot(&robot);

    pthread_t mover_thread, speed_thread;

    pthread_create(&mover_thread, NULL, move_robot, (void*)&robot);
    pthread_create(&speed_thread, NULL, change_speed, (void*)&robot);

    pthread_join(mover_thread, NULL);
    pthread_join(speed_thread, NULL);

    cleanup_robot(&robot);
    
    return 0;
}