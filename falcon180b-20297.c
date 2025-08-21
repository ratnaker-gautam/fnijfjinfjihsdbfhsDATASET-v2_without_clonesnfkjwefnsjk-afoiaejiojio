//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>

#define MAX_LIGHTS 4
#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2
#define PEDESTRIAN_LIGHT 3

int main() {
    int light_states[MAX_LIGHTS] = {RED_LIGHT, YELLOW_LIGHT, GREEN_LIGHT, PEDESTRIAN_LIGHT};
    pid_t pids[MAX_LIGHTS];

    for (int i = 0; i < MAX_LIGHTS; i++) {
        pids[i] = fork();

        if (pids[i] == 0) {
            switch (light_states[i]) {
                case RED_LIGHT:
                    printf("Light %d is red\n", i + 1);
                    sleep(1);
                    light_states[i] = YELLOW_LIGHT;
                    break;
                case YELLOW_LIGHT:
                    printf("Light %d is yellow\n", i + 1);
                    sleep(1);
                    light_states[i] = GREEN_LIGHT;
                    break;
                case GREEN_LIGHT:
                    printf("Light %d is green\n", i + 1);
                    sleep(3);
                    light_states[i] = YELLOW_LIGHT;
                    break;
                case PEDESTRIAN_LIGHT:
                    printf("Light %d is pedestrian\n", i + 1);
                    sleep(1);
                    light_states[i] = RED_LIGHT;
                    break;
            }
            exit(0);
        }
    }

    for (int i = 0; i < MAX_LIGHTS; i++) {
        waitpid(pids[i], NULL, 0);
    }

    return 0;
}