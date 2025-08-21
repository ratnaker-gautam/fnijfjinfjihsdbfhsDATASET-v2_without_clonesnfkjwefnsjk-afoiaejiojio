//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function prototypes
void init(void);
void changeLight(void);
void greenLight(void);
void redLight(void);
void yellowLight(void);

int main(void) {
    init();

    while(1) {
        changeLight();
        sleep(1);
    }

    return 0;
}

void init(void) {
    printf("Initializing traffic light...\n");
    sleep(2);
}

void changeLight(void) {
    int randNum = rand() % 3;

    switch(randNum) {
        case 0:
            greenLight();
            break;
        case 1:
            yellowLight();
            break;
        case 2:
            redLight();
            break;
    }
}

void greenLight(void) {
    printf("Green light is on...\n");
    sleep(5);
}

void redLight(void) {
    printf("Red light is on...\n");
    sleep(10);
}

void yellowLight(void) {
    printf("Yellow light is on...\n");
    sleep(3);
}