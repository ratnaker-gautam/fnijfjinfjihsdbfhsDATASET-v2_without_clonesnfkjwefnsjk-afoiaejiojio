//MISTRAL-7B DATASET v1.0 Category: Traffic Light Controller ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>

#define TRUE 1
#define FALSE 0

typedef struct {
    int red;
    int green;
    int yellow;
} TrafficLight;

void nand(int *a, int *b, int *output) {
    *output = (!!*a) & (!!*b);
}

void nor(int *a, int *b, int *output) {
    *output = !((!*a) & (!!*b));
}

void and(int *a, int *b, int *output) {
    *output = !(*a ^ *b);
}

void or(int *a, int *b, int *output) {
    *output = (*a | *b) & (!!(~*a & ~*b));
}

void xor(int *a, int *b, int *output) {
    *output = (*a ^ *b) & (!!(~*a & *b) | (!!*a & ~*b));
}

void not(int *input, int *output) {
    *output = !!*input;
}

void trafficLightController(TrafficLight *trafficLight) {
    int redRequest = FALSE, yellowRequest = FALSE, greenRequest = FALSE;

    int redEnabled = FALSE, yellowEnabled = FALSE, greenEnabled = FALSE;

    and(&redRequest, &greenRequest, &yellowRequest);

    nand(&yellowRequest, &redRequest, &greenEnabled);

    and(&redRequest, &yellowRequest, &redEnabled);

    and(&yellowRequest, &greenRequest, &yellowEnabled);

    xor(&redEnabled, &greenEnabled, &trafficLight->red);

    xor(&yellowEnabled, &redEnabled, &trafficLight->yellow);

    or(&greenEnabled, &yellowEnabled, &trafficLight->green);
}

int main() {
    TrafficLight trafficLight = {FALSE, FALSE, FALSE};

    trafficLightController(&trafficLight);

    printf("Traffic Light State:\nRed: %d\nGreen: %d\nYellow: %d\n", trafficLight.red, trafficLight.green, trafficLight.yellow);

    return 0;
}