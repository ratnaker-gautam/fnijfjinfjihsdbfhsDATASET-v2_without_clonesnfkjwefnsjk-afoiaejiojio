//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: grateful
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define RED 0
#define YELLOW 1
#define GREEN 2

int state = RED;
int duration[3] = {30, 10, 30};

void changeState() {
    if(state == RED) {
        state = GREEN;
    } else if(state == GREEN) {
        state = YELLOW;
    } else {
        state = RED;
    }
}

void timer(int t) {
    printf("Current state: ");
    switch(state) {
        case RED:
            printf("RED\n");
            break;
        case YELLOW:
            printf("YELLOW\n");
            break;
        case GREEN:
            printf("GREEN\n");
            break;
    }
    printf("Duration: %d seconds\n", duration[state]);
    sleep(t);
    changeState();
}

int main() {
    int i = 0;
    while(1) {
        timer(duration[state]);
        i++;
        if(i == 10) {
            i = 0;
            printf("\n\n");
        }
    }
    return 0;
}