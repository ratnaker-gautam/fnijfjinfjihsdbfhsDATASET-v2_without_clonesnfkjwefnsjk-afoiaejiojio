//MISTRAL-7B DATASET v1.0 Category: Elevator Simulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#define MAX_FLOORS 10
#define MIN_BUTTON 0
#define MAX_BUTTON 9
#define ELEVATOR_CAPACITY 5

typedef struct {
    int floor;
    int passengers[ELEVATOR_CAPACITY];
    int num_passengers;
} Elevator;

typedef struct {
    int floor;
    int button_pressed;
} Button;

Elevator elevator = {.floor = 0, .num_passengers = 0};
Button buttons[MAX_FLOORS];

void move_elevator(int dest_floor) {
    if (dest_floor < elevator.floor) {
        printf("Elevator is moving up to floor %d...\n", dest_floor);
        do {
            elevator.floor++;
            for (int i = 0; i < MAX_FLOORS; i++) {
                if (buttons[i].button_pressed && buttons[i].floor == elevator.floor) {
                    for (int j = 0; j < ELEVATOR_CAPACITY && elevator.num_passengers < ELEVATOR_CAPACITY; j++) {
                        elevator.passengers[j] = buttons[i].floor;
                        buttons[i].button_pressed = 0;
                        elevator.num_passengers++;
                    }
                }
            }
        } while (elevator.floor < dest_floor);
    } else {
        printf("Elevator is moving down to floor %d...\n", dest_floor);
        do {
            elevator.floor--;
            for (int i = 0; i < MAX_FLOORS; i++) {
                if (buttons[i].button_pressed && buttons[i].floor == elevator.floor) {
                    for (int j = 0; j < ELEVATOR_CAPACITY && elevator.num_passengers < ELEVATOR_CAPACITY; j++) {
                        elevator.passengers[j] = buttons[i].floor;
                        buttons[i].button_pressed = 0;
                        elevator.num_passengers++;
                    }
                }
            }
        } while (elevator.floor > dest_floor);
    }
    printf("Elevator has reached floor %d.\n", dest_floor);
}

void handle_button_press(int button_floor) {
    buttons[button_floor].button_pressed = 1;
    move_elevator(button_floor);
}

int main() {
    for (int i = 0; i < MAX_FLOORS; i++) {
        buttons[i].floor = i;
    }

    printf("Press the floor number you want to go to (0-9): ");
    int user_floor;
    scanf("%d", &user_floor);

    handle_button_press(user_floor);

    return 0;
}