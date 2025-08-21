//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 10
#define RED 'R'
#define GREEN 'G'
#define YELLOW 'Y'
#define MAX_WAIT_TIME 10

int wait_time[N];
int current_time[N];
char light[N];

void init() {
    for (int i = 0; i < N; i++) {
        wait_time[i] = rand() % MAX_WAIT_TIME + 1;
        current_time[i] = 0;
        light[i] = RED;
    }
}

void update_light(int i) {
    if (light[i] == RED) {
        light[i] = GREEN;
    } else if (light[i] == GREEN) {
        light[i] = YELLOW;
    } else if (light[i] == YELLOW) {
        light[i] = RED;
    }
}

void print_lights() {
    for (int i = 0; i < N; i++) {
        printf("%c", light[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    init();

    while (1) {
        printf("Current lights: ");
        print_lights();
        for (int i = 0; i < N; i++) {
            current_time[i]++;
            if (current_time[i] >= wait_time[i]) {
                update_light(i);
                current_time[i] = 0;
            }
        }
        printf("\n");
        fflush(stdout);
        sleep(1);
    }

    return 0;
}