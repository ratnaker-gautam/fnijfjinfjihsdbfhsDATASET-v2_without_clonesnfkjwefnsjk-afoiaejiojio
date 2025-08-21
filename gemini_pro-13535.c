//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <termios.h>

#define MOVE_FORWARD 'w'
#define MOVE_BACKWARD 's'
#define TURN_LEFT 'a'
#define TURN_RIGHT 'd'
#define EXIT 'q'

void get_user_input(char *c) {
    *c = getchar();
}

void move_forward() {
    printf("Moving forward...");
}

void move_backward() {
    printf("Moving backward...");
}

void turn_left() {
    printf("Turning left...");
}

void turn_right() {
    printf("Turning right...");
}

int main() {
    char c;

    while (c != EXIT) {
        get_user_input(&c);

        switch (c) {
            case MOVE_FORWARD:
                move_forward();
                break;
            case MOVE_BACKWARD:
                move_backward();
                break;
            case TURN_LEFT:
                turn_left();
                break;
            case TURN_RIGHT:
                turn_right();
                break;
            case EXIT:
                printf("Exiting...");
                break;
            default:
                printf("Invalid input");
                break;
        }
    }

    return 0;
}