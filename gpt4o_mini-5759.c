//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>
#include <termios.h>
#include <fcntl.h>

#define MAX_CARS 5
#define LANE_LENGTH 20

typedef struct {
    int id;
    int position;
} Car;

Car cars[MAX_CARS];
pthread_t car_threads[MAX_CARS];
int running = 1;

void* move_car(void* arg) {
    Car* car = (Car*) arg;

    while (running) {
        sleep(1);
        car->position = (car->position + 1) % LANE_LENGTH;
    }
    return NULL;
}

void display_lane() {
    char lane[LANE_LENGTH + 1];
    memset(lane, ' ', LANE_LENGTH);
    lane[LANE_LENGTH] = '\0';

    for (int i = 0; i < MAX_CARS; i++) {
        if (cars[i].position >= 0 && cars[i].position < LANE_LENGTH) {
            lane[cars[i].position] = 'A' + i;  // Assign letters A, B, C... for cars
        }
    }

    printf("\rLane: [%s]", lane);
    fflush(stdout);
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    char ch;
    int ret;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    ret = read(STDIN_FILENO, &ch, 1);

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    if(ret == 1) {
        return ch;
    }

    return 0;
}

void control_cars() {
    int ch;
    while (running) {
        ch = kbhit();
        if (ch) {
            switch (ch) {
                case 'q':
                    running = 0;
                    break;
                case '1': // Move car 1
                    cars[0].position = (cars[0].position + 1) % LANE_LENGTH;
                    break;
                case '2': // Move car 2
                    cars[1].position = (cars[1].position + 1) % LANE_LENGTH;
                    break;
                case '3': // Move car 3
                    cars[2].position = (cars[2].position + 1) % LANE_LENGTH;
                    break;
                case '4': // Move car 4
                    cars[3].position = (cars[3].position + 1) % LANE_LENGTH;
                    break;
                case '5': // Move car 5
                    cars[4].position = (cars[4].position + 1) % LANE_LENGTH;
                    break;
            }
        }
        display_lane();
        usleep(100000); // Sleep for 100ms
    }
}

int main() {
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].id = i;
        cars[i].position = rand() % LANE_LENGTH;
        pthread_create(&car_threads[i], NULL, move_car, (void*)&cars[i]);
    }

    control_cars();

    running = 0;
    for (int i = 0; i < MAX_CARS; i++) {
        pthread_join(car_threads[i], NULL);
    }

    printf("\nSimulation ended.\n");
    return 0;
}