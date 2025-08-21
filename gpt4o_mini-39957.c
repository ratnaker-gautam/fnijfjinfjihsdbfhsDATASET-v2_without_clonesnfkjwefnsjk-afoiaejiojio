//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void showInstructions() {
    printf("Welcome to the Happy Drone Remote Control!\n");
    printf("Let's have some fun controlling your drone!\n");
    printf("===========================================\n");
    printf("Available Commands:\n");
    printf("1. F - Move Forward\n");
    printf("2. B - Move Backward\n");
    printf("3. U - Move Up\n");
    printf("4. D - Move Down\n");
    printf("5. L - Rotate Left\n");
    printf("6. R - Rotate Right\n");
    printf("7. Q - Quit the program\n");
    printf("===========================================\n");
}

void executeCommand(char command) {
    switch (command) {
        case 'F':
            printf("🎈 The drone is happily moving forward!\n");
            break;
        case 'B':
            printf("🚁 The drone is going backward with style!\n");
            break;
        case 'U':
            printf("☁️ The drone is rising up to the fluffy clouds!\n");
            break;
        case 'D':
            printf("🌍 The drone is going down to explore the ground!\n");
            break;
        case 'L':
            printf("↩️ The drone is spinning left with joy!\n");
            break;
        case 'R':
            printf("↪️ The drone is rotating right, flying like a bird!\n");
            break;
        case 'Q':
            printf("😢 The drone is sad to see you go. Goodbye!\n");
            break;
        default:
            printf("❓ Huh? That's not a valid command! Try again!\n");
    }
}

int main() {
    char command[10];
    
    showInstructions();
    
    while (1) {
        printf("Enter a command (F, B, U, D, L, R, Q): ");
        fgets(command, sizeof(command), stdin);
        
        // Remove the newline character from input
        command[strcspn(command, "\n")] = 0;

        // Ensure only the first character is processed
        char userCommand = command[0];
        
        if (userCommand == 'Q') {
            executeCommand(userCommand);
            break;
        }

        executeCommand(userCommand);
    }

    return 0;
}