//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: Ken Thompson
#include <stdio.h>
#include <unistd.h>

enum State { RED, YELLOW, GREEN };

void print_light(enum State state) {
    switch (state) {
        case RED:
            printf("Traffic Light: RED\n");
            break;
        case YELLOW:
            printf("Traffic Light: YELLOW\n");
            break;
        case GREEN:
            printf("Traffic Light: GREEN\n");
            break;
    }
    fflush(stdout); // Ensure the output is visible immediately
}

void traffic_light_controller() {
    enum State current_state = RED; // Starting with RED light
    int cycle_time = 10; // Total cycle time in seconds

    while (1) { // Infinite loop to simulate continuous traffic light operation
        print_light(current_state);

        switch (current_state) {
            case RED:
                sleep(7); // RED for 7 seconds
                current_state = GREEN; // Go to GREEN
                break;
            case GREEN:
                print_light(current_state);
                sleep(5); // GREEN for 5 seconds
                current_state = YELLOW; // Go to YELLOW
                break;
            case YELLOW:
                print_light(current_state);
                sleep(2); // YELLOW for 2 seconds
                current_state = RED; // Go back to RED
                break;
        }
    }
}

int main() {
    printf("Traffic Light Controller started...\n");
    traffic_light_controller();
    return 0; // Although this would never be reached in our implementation
}