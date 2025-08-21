//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

// Message queue key
#define MSG_KEY 1234

// Message types
#define CAR_ARRIVES 1
#define CAR_LEAVES 2

// Traffic light states
#define RED 0
#define GREEN 1
#define YELLOW 2

// Traffic light colors
#define RED_COLOR "\033[31m"
#define GREEN_COLOR "\033[32m"
#define YELLOW_COLOR "\033[33m"
#define RESET_COLOR "\033[0m"

// Function to get traffic light color
char *get_color(int state) {
    switch (state) {
        case RED:
            return RED_COLOR;
        case GREEN:
            return GREEN_COLOR;
        case YELLOW:
            return YELLOW_COLOR;
        default:
            return RESET_COLOR;
    }
}

int main() {
    // Create message queue
    int msg_id = msgget(MSG_KEY, IPC_CREAT | 0666);
    if (msg_id == -1) {
        perror("msgget");
        return EXIT_FAILURE;
    }

    // Initialize traffic light state
    int state = RED;

    // Loop forever
    while (1) {
        // Receive message from car
        struct msgbuf {
            long mtype;
            char mtext[1];
        } msg;
        if (msgrcv(msg_id, &msg, sizeof(msg.mtext), 0, 0) == -1) {
            perror("msgrcv");
            return EXIT_FAILURE;
        }

        // Handle message
        switch (msg.mtext[0]) {
            case CAR_ARRIVES:
                // A car arrives
                if (state == RED) {
                    // Turn traffic light yellow
                    state = YELLOW;
                    printf("%sCar arrives. Traffic light turned yellow.%s\n", get_color(state), RESET_COLOR);
                    sleep(1); // Simulate time taken to change light
                }
                break;
            case CAR_LEAVES:
                // A car leaves
                if (state == YELLOW) {
                    // Turn traffic light green
                    state = GREEN;
                    printf("%sCar leaves. Traffic light turned green.%s\n", get_color(state), RESET_COLOR);
                    sleep(1); // Simulate time taken to change light
                } else if (state == GREEN) {
                    // Turn traffic light red
                    state = RED;
                    printf("%sTraffic light turned red.%s\n", get_color(state), RESET_COLOR);
                    sleep(1); // Simulate time taken to change light
                }
                break;
        }
    }

    return EXIT_SUCCESS;
}