//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_COMMAND_LENGTH 100

void showMenu() {
    printf("\n--- Welcome to the Awesome Drone Remote Control! ---\n");
    printf("Available Commands:\n");
    printf("1. Take Off\n");
    printf("2. Land\n");
    printf("3. Move Up\n");
    printf("4. Move Down\n");
    printf("5. Move Forward\n");
    printf("6. Move Backward\n");
    printf("7. Rotate Left\n");
    printf("8. Rotate Right\n");
    printf("9. Status Check\n");
    printf("0. Exit\n");
    printf("---------------------------------------------------\n");
    printf("Enter your command: ");
}

void takeOff() {
    printf("🚀 Taking off! The drone is now soaring into the sky!\n");
}

void land() {
    printf("🛬 Landing! The drone has safely touched down.\n");
}

void moveUp() {
    printf("⬆️ Moving up! Higher and higher into the clouds!\n");
}

void moveDown() {
    printf("⬇️ Descending! Time to get a closer look at the ground!\n");
}

void moveForward() {
    printf("➡️ Moving forward! Let's explore new horizons!\n");
}

void moveBackward() {
    printf("⬅️ Moving backward! Retracing our steps!\n");
}

void rotateLeft() {
    printf("🔄 Rotating left! Spin around and enjoy the view!\n");
}

void rotateRight() {
    printf("🔄 Rotating right! The drone is doing a twirl!\n");
}

void statusCheck() {
    printf("📊 Status Check: All systems go! Battery at 85%%, signal strong!\n");
}

int main() {
    char command[MAX_COMMAND_LENGTH];

    while (1) {
        showMenu();
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0;  // Remove trailing newline

        if (strcmp(command, "1") == 0) {
            takeOff();
        } else if (strcmp(command, "2") == 0) {
            land();
        } else if (strcmp(command, "3") == 0) {
            moveUp();
        } else if (strcmp(command, "4") == 0) {
            moveDown();
        } else if (strcmp(command, "5") == 0) {
            moveForward();
        } else if (strcmp(command, "6") == 0) {
            moveBackward();
        } else if (strcmp(command, "7") == 0) {
            rotateLeft();
        } else if (strcmp(command, "8") == 0) {
            rotateRight();
        } else if (strcmp(command, "9") == 0) {
            statusCheck();
        } else if (strcmp(command, "0") == 0) {
            printf("👋 Goodbye! Have a great day!\n");
            break; // Exit the loop
        } else {
            printf("❌ Invalid command! Please try again.\n");
        }
        
        sleep(1); // Short delay before the next command
    }

    return 0;
}