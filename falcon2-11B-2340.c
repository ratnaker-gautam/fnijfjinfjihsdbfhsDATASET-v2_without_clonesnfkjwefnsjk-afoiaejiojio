//Falcon2-11B DATASET v1.0 Category: Elevator Simulation ; Style: shocked
#include <stdio.h>
#include <stdbool.h>

int main() {
    int floor1 = 1;
    int floor2 = 2;
    int floor3 = 3;
    int floor4 = 4;
    int floor5 = 5;
    int floor6 = 6;
    int floor7 = 7;
    int floor8 = 8;
    int floor9 = 9;
    int floor10 = 10;

    int elevator1Pos = 0;
    int elevator2Pos = 0;

    int simulationTime = 10;

    void simulateElevatorMovement(int floor) {
        if (elevator1Pos!= floor) {
            printf("ELEVATOR 1 MOVING TO FLOOR %d\n", floor);
            elevator1Pos = floor;
        }

        if (elevator2Pos!= floor) {
            printf("ELEVATOR 2 MOVING TO FLOOR %d\n", floor);
            elevator2Pos = floor;
        }

        printf("CURRENT FLOOR: %d\n", floor);
        printf("ELEVATOR 1 POSITION: %d\n", elevator1Pos);
        printf("ELEVATOR 2 POSITION: %d\n", elevator2Pos);
        printf("\n");
    }

    void simulateElevatorButtonPress(int floor) {
        if (elevator1Pos!= floor) {
            printf("ELEVATOR 1 STOPPED AT FLOOR %d\n", floor);
            elevator1Pos = floor;
            printf("ELEVATOR 1 GOING TO FLOOR %d\n", floor);
        }

        if (elevator2Pos!= floor) {
            printf("ELEVATOR 2 STOPPED AT FLOOR %d\n", floor);
            elevator2Pos = floor;
            printf("ELEVATOR 2 GOING TO FLOOR %d\n", floor);
        }
    }

    void simulateElevatorArrival() {
        if (elevator1Pos == floor1 || elevator1Pos == floor2 || elevator1Pos == floor3 || elevator1Pos == floor4 || elevator1Pos == floor5 || elevator1Pos == floor6 || elevator1Pos == floor7 || elevator1Pos == floor8 || elevator1Pos == floor9 || elevator1Pos == floor10) {
            printf("ELEVATOR 1 HAS ARRIVED\n");
        }

        if (elevator2Pos == floor1 || elevator2Pos == floor2 || elevator2Pos == floor3 || elevator2Pos == floor4 || elevator2Pos == floor5 || elevator2Pos == floor6 || elevator2Pos == floor7 || elevator2Pos == floor8 || elevator2Pos == floor9 || elevator2Pos == floor10) {
            printf("ELEVATOR 2 HAS ARRIVED\n");
        }
    }

    int mainLoop() {
        while (simulationTime > 0) {
            simulateElevatorMovement(elevator1Pos);
            simulateElevatorMovement(elevator2Pos);

            if (elevator1Pos!= floor1 && elevator1Pos!= floor2 && elevator1Pos!= floor3 && elevator1Pos!= floor4 && elevator1Pos!= floor5 && elevator1Pos!= floor6 && elevator1Pos!= floor7 && elevator1Pos!= floor8 && elevator1Pos!= floor9 && elevator1Pos!= floor10) {
                simulateElevatorButtonPress(floor1);
            }

            if (elevator2Pos!= floor1 && elevator2Pos!= floor2 && elevator2Pos!= floor3 && elevator2Pos!= floor4 && elevator2Pos!= floor5 && elevator2Pos!= floor6 && elevator2Pos!= floor7 && elevator2Pos!= floor8 && elevator2Pos!= floor9 && elevator2Pos!= floor10) {
                simulateElevatorButtonPress(floor1);
            }

            simulateElevatorArrival();

            printf("SIMULATION TIME: %d\n", simulationTime);

            simulationTime--;
        }
    }

    mainLoop();

    return 0;
}