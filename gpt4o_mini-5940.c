//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

void clearScreen() {
    printf("\033[H\033[J");
}

void printInstructions() {
    printf(" ===================== \n");
    printf("   Drone Remote Control \n");
    printf(" ===================== \n");
    printf(" Commands: \n");
    printf("   W - Move Up  \n");
    printf("   S - Move Down \n");
    printf("   A - Move Left \n");
    printf("   D - Move Right \n");
    printf("   Q - Rotate Left \n");
    printf("   E - Rotate Right \n");
    printf("   X - Land \n");
    printf("   Z - Take Off \n");
    printf("   H - Help \n");
    printf("   ESC - Exit\n");
}

int getch(void) {
    struct termios oldt, newt;
    int ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}

void droneAction(char command) {
    switch (command) {
        case 'w':
            printf("Drone is moving UP! 🚀\n");
            break;
        case 's':
            printf("Drone is moving DOWN! 🛬\n");
            break;
        case 'a':
            printf("Drone is moving LEFT! ⬅️\n");
            break;
        case 'd':
            printf("Drone is moving RIGHT! ➡️\n");
            break;
        case 'q':
            printf("Drone is rotating LEFT! 🔄\n");
            break;
        case 'e':
            printf("Drone is rotating RIGHT! 🔄\n");
            break;
        case 'x':
            printf("Drone is LANDING! 🌍\n");
            break;
        case 'z':
            printf("Drone is TAKING OFF! 🛫\n");
            break;
        case 'h':
            printInstructions();
            break;
        case 27: // ESC Key
            printf("Exiting. Goodbye! 👋\n");
            exit(0);
            break;
        default:
            printf("Unknown command! Type 'H' for help. ⚠️\n");
            break;
    }
}

int main() {
    char command;
    
    clearScreen();
    printInstructions();
    
    while (1) {
        command = getch();
        droneAction(command);
        sleep(1);  // cool down period for commands
        printf("\n");
    }
    
    return 0;
}