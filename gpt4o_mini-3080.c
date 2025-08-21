//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

enum State {RED, GREEN, YELLOW};

const char* stateToString(enum State state) {
    switch (state) {
        case RED: return "Romeo: I stand alone, red lights ever-tall, forbidding passage, 'tis fate's cruel call.";
        case GREEN: return "Juliet: O sweet green glow, my heart begins to race; to cross or not, love's dangerous embrace.";
        case YELLOW: return "Chorus: Behold the yellow light, a warning cry; from passion's edge, put haste aside.";
    }
    return "";
}

void displayLight(enum State state) {
    printf("%s\n", stateToString(state));
    fflush(stdout);
}

void trafficLightController() {
    enum State currentState = RED;
    int cycles = 0;

    while (cycles < 10) {
        switch (currentState) {
            case RED:
                displayLight(RED);
                sleep(5); // Red light duration
                currentState = GREEN;
                break;
            case GREEN:
                displayLight(GREEN);
                sleep(4); // Green light duration
                currentState = YELLOW;
                break;
            case YELLOW:
                displayLight(YELLOW);
                sleep(2); // Yellow light duration
                currentState = RED;
                break;
        }
        cycles++;
    }
}

void announceTheEnd() {
    printf("Chorus: Thus ends our tale, in light's embrace—of love and traffic's fleeting race.\n");
}

int main() {
    printf("Chorus: In Verona's streets, the lights do sway,\n"
           "To guide our lovers by night and day.\n"
           "Let us commence this eternal play!\n");
    
    trafficLightController();

    announceTheEnd();
    return 0;
}