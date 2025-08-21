//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <signal.h>
#include <sys/wait.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_LIGHT 4

#define LIGHT_INTERVAL 5
#define PEDESTRIAN_INTERVAL 15

void traffic_light_controller(int* light_state, int* pedestrian_state) {
    int i = 0;
    while (1) {
        if (*light_state == RED_LIGHT) {
            printf("Traffic light is red\n");
            sleep(LIGHT_INTERVAL);
            *light_state = YELLOW_LIGHT;
        } else if (*light_state == YELLOW_LIGHT) {
            printf("Traffic light is yellow\n");
            sleep(LIGHT_INTERVAL);
            *light_state = GREEN_LIGHT;
        } else if (*light_state == GREEN_LIGHT) {
            printf("Traffic light is green\n");
            sleep(LIGHT_INTERVAL);
            *light_state = RED_LIGHT;
        } else if (*light_state == PEDESTRIAN_LIGHT) {
            printf("Pedestrian light is on\n");
            sleep(PEDESTRIAN_INTERVAL);
            *pedestrian_state = 0;
        }
        i++;
        if (i == 10) {
            i = 0;
            printf("Changing pedestrian light\n");
            *pedestrian_state = 1;
        }
    }
}

int main(int argc, char* argv[]) {
    int light_state = RED_LIGHT;
    int pedestrian_state = 0;

    signal(SIGINT, SIG_IGN);
    signal(SIGQUIT, SIG_IGN);

    pid_t pid = fork();

    if (pid == -1) {
        printf("Fork failed\n");
        return 1;
    } else if (pid == 0) {
        traffic_light_controller(&light_state, &pedestrian_state);
        return 0;
    } else {
        while (1) {
            sleep(1);
            printf("Current state: ");
            if (light_state == RED_LIGHT) {
                printf("red\n");
            } else if (light_state == YELLOW_LIGHT) {
                printf("yellow\n");
            } else if (light_state == GREEN_LIGHT) {
                printf("green\n");
            } else if (light_state == PEDESTRIAN_LIGHT) {
                printf("pedestrian\n");
            }
        }
    }

    return 0;
}