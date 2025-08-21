//Falcon2-11B DATASET v1.0 Category: Elevator Simulation ; Style: energetic
#include <stdio.h>

int main() {
    // Define the number of floors and elevator capacity
    int numFloors = 5;
    int capacity = 10;

    // Initialize elevator position
    int elevatorPos = 1;

    // Variable to track if the elevator is moving
    int isMoving = 0;

    // Variable to track if the elevator is on the ground floor
    int isOnGround = 1;

    // Variable to track if the elevator is on the top floor
    int isOnTop = 0;

    // Function to simulate moving the elevator
    void moveElevator() {
        // Check if elevator is on ground floor
        if (elevatorPos == 1) {
            // If so, increment position and toggle movement flag
            elevatorPos++;
            isMoving = 1;
        } else {
            // If not, check if elevator is moving
            if (isMoving == 1) {
                // If moving, decrement position and toggle movement flag
                elevatorPos--;
                isMoving = 0;
            }
        }
    }

    // Function to simulate calling the elevator
    void callElevator() {
        // Check if elevator is on top floor
        if (elevatorPos == numFloors) {
            // If so, increment position and toggle movement flag
            elevatorPos++;
            isMoving = 1;
        } else {
            // If not, check if elevator is on ground floor
            if (isOnGround == 1) {
                // If so, increment position and toggle movement flag
                elevatorPos++;
                isMoving = 1;
            } else {
                // If not, check if elevator is on top floor
                if (isOnTop == 1) {
                    // If so, increment position and toggle movement flag
                    elevatorPos++;
                    isMoving = 1;
                } else {
                    // If not, decrement position and toggle movement flag
                    elevatorPos--;
                    isMoving = 0;
                }
            }
        }
    }

    // Function to simulate entering the elevator
    void enterElevator() {
        // Check if elevator is moving
        if (isMoving == 1) {
            // If so, increment capacity and toggle movement flag
            capacity++;
            isMoving = 0;
        } else {
            // If not, check if capacity is at maximum
            if (capacity < numFloors) {
                // If not, increment capacity and toggle movement flag
                capacity++;
                isMoving = 0;
            } else {
                // If so, reset capacity and toggle movement flag
                capacity = 0;
                isMoving = 0;
            }
        }
    }

    // Function to simulate exiting the elevator
    void exitElevator() {
        // Check if elevator is moving
        if (isMoving == 1) {
            // If so, decrement capacity and toggle movement flag
            capacity--;
            isMoving = 0;
        } else {
            // If not, check if capacity is at zero
            if (capacity == 0) {
                // If so, reset position and toggle movement flag
                elevatorPos = 1;
                isMoving = 1;
            } else {
                // If not, decrement capacity and toggle movement flag
                capacity--;
                isMoving = 0;
            }
        }
    }

    // Main loop to simulate elevator operation
    while (1) {
        // Check if elevator is on the ground floor
        if (elevatorPos == 1 && isOnGround == 1) {
            // If so, call elevator and enter if available
            callElevator();
            if (capacity < numFloors) {
                enterElevator();
            }
        } else {
            // If not, check if elevator is moving
            if (isMoving == 1) {
                // If so, exit if available
                exitElevator();
                if (capacity == 0) {
                    elevatorPos = 1;
                    isOnGround = 1;
                    isOnTop = 0;
                }
            } else {
                // If not, move elevator and call elevator if on floor
                moveElevator();
                callElevator();
            }
        }
    }

    return 0;
}