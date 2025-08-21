//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

/* Define structures */
typedef struct drone {
    int x;
    int y;
    int z;
    int speed;
} Drone;

typedef struct remote {
    int chan;
    int freq;
    int power;
} Remote;

/* Initialize drone */
void initDrone(Drone* d) {
    d->x = 0;
    d->y = 0;
    d->z = 0;
    d->speed = 0;
}

/* Initialize remote */
void initRemote(Remote* r) {
    r->chan = 1;
    r->freq = 100;
    r->power = 0;
}

/* Move drone forward */
void moveForward(Drone* d) {
    d->z += d->speed;
}

/* Move drone backward */
void moveBackward(Drone* d) {
    d->z -= d->speed;
}

/* Move drone left */
void moveLeft(Drone* d) {
    d->x -= d->speed;
}

/* Move drone right */
void moveRight(Drone* d) {
    d->x += d->speed;
}

/* Increase drone speed */
void increaseSpeed(Drone* d) {
    d->speed += 1;
}

/* Decrease drone speed */
void decreaseSpeed(Drone* d) {
    d->speed -= 1;
}

/* Turn on remote */
void turnOnRemote(Remote* r) {
    printf("Turning on remote...\n");
}

/* Turn off remote */
void turnOffRemote(Remote* r) {
    printf("Turning off remote...\n");
}

/* Set remote channel */
void setChannel(Remote* r, int chan) {
    r->chan = chan;
}

/* Set remote frequency */
void setFrequency(Remote* r, int freq) {
    r->freq = freq;
}

/* Set remote power */
void setPower(Remote* r, int power) {
    r->power = power;
}

/* Main function */
int main() {
    /* Initialize drone */
    Drone d;
    initDrone(&d);

    /* Initialize remote */
    Remote r;
    initRemote(&r);

    /* Turn on remote */
    turnOnRemote(&r);

    /* Set remote channel */
    setChannel(&r, 1);

    /* Set remote frequency */
    setFrequency(&r, 100);

    /* Set remote power */
    setPower(&r, 0);

    /* Move drone forward */
    moveForward(&d);

    /* Move drone left */
    moveLeft(&d);

    /* Increase drone speed */
    increaseSpeed(&d);

    /* Turn off remote */
    turnOffRemote(&r);

    return 0;
}