//Falcon2-11B DATASET v1.0 Category: Drone Remote Control ; Style: recursive
// Recursive Drone Remote Control Program

#include <stdio.h>

int main() {
  // Function to move the drone up
  void moveUp() {
    printf("Moving Up...\n");
  }

  // Function to move the drone down
  void moveDown() {
    printf("Moving Down...\n");
  }

  // Function to move the drone left
  void moveLeft() {
    printf("Moving Left...\n");
  }

  // Function to move the drone right
  void moveRight() {
    printf("Moving Right...\n");
  }

  // Recursive function to control the drone
  void controlDrone() {
    printf("Controlling the Drone...\n");
    printf("Choose an action:\n");
    printf("1. Move Up\n");
    printf("2. Move Down\n");
    printf("3. Move Left\n");
    printf("4. Move Right\n");
    int choice;
    scanf("%d", &choice);

    switch(choice) {
      case 1:
        moveUp();
        break;
      case 2:
        moveDown();
        break;
      case 3:
        moveLeft();
        break;
      case 4:
        moveRight();
        break;
      default:
        printf("Invalid Choice!\n");
        controlDrone();
        break;
    }
  }

  controlDrone();

  return 0;
}