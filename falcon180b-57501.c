//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <string.h>
#include <math.h>
#include <sys/time.h>
#include <pthread.h>

#define PI 3.14159265359
#define DEG2RAD (PI/180.0)
#define RAD2DEG (180.0/PI)

typedef struct {
    float roll;
    float pitch;
    float yaw;
    float thrust;
} drone_state_t;

typedef struct {
    int fd;
    int flight_mode;
    drone_state_t state;
    pthread_mutex_t lock;
} drone_t;

void *drone_thread(void *arg);

int main() {
    drone_t drone;
    drone.fd = 0;
    drone.flight_mode = 0;
    drone.state.roll = 0;
    drone.state.pitch = 0;
    drone.state.yaw = 0;
    drone.state.thrust = 0;

    pthread_mutex_init(&drone.lock, NULL);

    pthread_t thread_id;
    pthread_create(&thread_id, NULL, drone_thread, &drone);

    while(1) {
        sleep(1);
    }

    return 0;
}

void *drone_thread(void *arg) {
    drone_t *drone = (drone_t *)arg;
    int rc = 0;

    while(1) {
        pthread_mutex_lock(&drone->lock);

        rc = read(drone->fd, &drone->state, sizeof(drone_state_t));
        if(rc <= 0) {
            printf("Error reading from drone\n");
            break;
        }

        pthread_mutex_unlock(&drone->lock);

        usleep(100000);
    }

    return NULL;
}