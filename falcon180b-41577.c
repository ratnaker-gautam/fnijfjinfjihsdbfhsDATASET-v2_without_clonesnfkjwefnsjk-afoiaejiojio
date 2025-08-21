//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

#define RED 0
#define GREEN 1
#define YELLOW 2

#define LIGHT_CHANGE_DELAY 5

int main() {
    int state = RED;
    int pid;
    int status;

    while(1) {
        printf("Current state: ");
        switch(state) {
            case RED:
                printf("Red\n");
                break;
            case GREEN:
                printf("Green\n");
                break;
            case YELLOW:
                printf("Yellow\n");
                break;
        }

        switch(state) {
            case RED:
                state = GREEN;
                break;
            case GREEN:
                state = YELLOW;
                break;
            case YELLOW:
                state = RED;
                break;
        }

        pid = fork();
        if(pid == 0) {
            sleep(LIGHT_CHANGE_DELAY);
            system("clear");
            printf("Light changed to ");
            switch(state) {
                case RED:
                    printf("Red\n");
                    break;
                case GREEN:
                    printf("Green\n");
                    break;
                case YELLOW:
                    printf("Yellow\n");
                    break;
            }
            exit(0);
        } else {
            wait(&status);
        }
    }

    return 0;
}