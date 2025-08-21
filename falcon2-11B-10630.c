//Falcon2-11B DATASET v1.0 Category: Traffic Light Controller ; Style: modular
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <pthread.h>

typedef enum {
    GREEN,
    YELLOW,
    RED
} LightState;

typedef struct {
    LightState state;
    bool on;
} Light;

Light greenLight;
Light yellowLight;
Light redLight;

void *greenLightThread(void *args) {
    while (true) {
        if (greenLight.state == GREEN) {
            greenLight.on = true;
            usleep(100000);
            greenLight.on = false;
        } else if (greenLight.state == YELLOW) {
            yellowLight.on = true;
            usleep(50000);
            yellowLight.on = false;
        } else if (greenLight.state == RED) {
            redLight.on = true;
            usleep(50000);
            redLight.on = false;
        }
    }
    return NULL;
}

void *yellowLightThread(void *args) {
    while (true) {
        if (yellowLight.state == YELLOW) {
            yellowLight.on = true;
            usleep(50000);
            yellowLight.on = false;
        } else if (yellowLight.state == GREEN) {
            greenLight.on = true;
            usleep(100000);
            greenLight.on = false;
        } else if (yellowLight.state == RED) {
            redLight.on = true;
            usleep(50000);
            redLight.on = false;
        }
    }
    return NULL;
}

void *redLightThread(void *args) {
    while (true) {
        if (redLight.state == RED) {
            redLight.on = true;
            usleep(50000);
            redLight.on = false;
        } else if (redLight.state == GREEN) {
            greenLight.on = true;
            usleep(100000);
            greenLight.on = false;
        } else if (redLight.state == YELLOW) {
            yellowLight.on = true;
            usleep(50000);
            yellowLight.on = false;
        }
    }
    return NULL;
}

int main() {
    pthread_t greenLightThreadID, yellowLightThreadID, redLightThreadID;

    greenLight.state = GREEN;
    greenLight.on = false;
    yellowLight.state = YELLOW;
    yellowLight.on = false;
    redLight.state = RED;
    redLight.on = false;

    pthread_create(&greenLightThreadID, NULL, greenLightThread, NULL);
    pthread_create(&yellowLightThreadID, NULL, yellowLightThread, NULL);
    pthread_create(&redLightThreadID, NULL, redLightThread, NULL);

    while (true) {
        if (greenLight.state == RED) {
            greenLight.state = GREEN;
            yellowLight.state = YELLOW;
            redLight.state = RED;
            greenLight.on = false;
            yellowLight.on = false;
            redLight.on = false;
        } else if (greenLight.state == YELLOW) {
            greenLight.state = RED;
            yellowLight.state = GREEN;
            redLight.state = RED;
            greenLight.on = false;
            yellowLight.on = false;
            redLight.on = false;
        } else if (greenLight.state == GREEN) {
            greenLight.state = RED;
            yellowLight.state = RED;
            redLight.state = GREEN;
            greenLight.on = false;
            yellowLight.on = false;
            redLight.on = false;
        }
    }

    return 0;
}