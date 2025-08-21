//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 0
#define YELLOW 1
#define GREEN 2
#define PEDESTRIAN 3
#define PEDESTRIAN_RED 4

int state = RED;
int pedestrianState = PEDESTRIAN;
int pedestrianTimer = 0;
int lightTimer = 0;

void changeState() {
    switch(state) {
        case RED:
            printf("Traffic light is red.\n");
            state = GREEN;
            break;
        case GREEN:
            printf("Traffic light is green.\n");
            state = YELLOW;
            break;
        case YELLOW:
            printf("Traffic light is yellow.\n");
            state = RED;
            break;
    }
}

void changePedestrianState() {
    switch(pedestrianState) {
        case PEDESTRIAN_RED:
            printf("Pedestrian light is red.\n");
            pedestrianState = PEDESTRIAN;
            break;
        case PEDESTRIAN:
            printf("Pedestrian light is green.\n");
            pedestrianState = PEDESTRIAN_RED;
            break;
    }
}

void pedestrianCrossing() {
    if(pedestrianState == PEDESTRIAN) {
        printf("Pedestrians are crossing.\n");
    }
}

void startLight() {
    lightTimer = 0;
    changeState();
}

void startPedestrian() {
    pedestrianTimer = 0;
    changePedestrianState();
}

void loop() {
    if(state == RED) {
        printf("Cars are waiting.\n");
    } else if(state == GREEN) {
        printf("Cars are moving.\n");
    } else if(state == YELLOW) {
        printf("Cars are slowing down.\n");
    }

    if(pedestrianState == PEDESTRIAN_RED) {
        printf("Pedestrians are waiting.\n");
    } else if(pedestrianState == PEDESTRIAN) {
        printf("Pedestrians are crossing.\n");
    }

    if(lightTimer >= 5) {
        changeState();
        lightTimer = 0;
    }

    if(pedestrianTimer >= 10) {
        changePedestrianState();
        pedestrianTimer = 0;
    }

    lightTimer++;
    pedestrianTimer++;
}

int main() {
    srand(time(NULL));
    startLight();
    startPedestrian();

    while(1) {
        loop();
        usleep(100000);
    }

    return 0;
}