//Gemma-7B DATASET v1.0 Category: Elevator Simulation ; Style: Alan Turing
#include <stdio.h>

int main()
{
  int floor, currentFloor = 1, direction = 0, elevatorFull = 0, passengers = 0;

  // Elevator control panel
  printf("Current Floor: %d\n", currentFloor);
  printf("Direction: Up(1) / Down(2) / Stop(3)\n");
  printf("Enter your choice: ");

  // Get user input
  int choice = scanf("%d");

  // Logic for elevator movement
  switch (choice)
  {
    case 1:
      if (elevatorFull == 0 && passengers < 10)
      {
        currentFloor++;
        passengers++;
        printf("Moving up... Floor %d reached.\n", currentFloor);
      }
      else
      {
        printf("Elevator is full or capacity reached.\n");
      }
      break;

    case 2:
      if (currentFloor > 1)
      {
        currentFloor--;
        passengers--;
        printf("Moving down... Floor %d reached.\n", currentFloor);
      }
      else
      {
        printf("Current floor is the ground floor.\n");
      }
      break;

    case 3:
      printf("Stopping... Floor %d reached.\n", currentFloor);
      elevatorFull = 0;
      passengers = 0;
      break;

    default:
      printf("Invalid input. Please try again.\n");
  }

  // Update the current floor
  printf("Current Floor: %d\n", currentFloor);

  return 0;
}