//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_COMMAND_LENGTH 20
#define DRONE_HEIGHT 0

typedef enum {
    LAND,
    TAKE_OFF,
    MOVE_LEFT,
    MOVE_RIGHT,
    MOVE_UP,
    MOVE_DOWN,
    SPIN,
    DANCE,
    GOODBYE
} Commands;

void displayInstructions() {
    printf("\nWelcome to the Crazy Drone Remote Control!\n");
    printf("Here are your magical commands:\n");
    printf("1. TAKE_OFF - Lift off into the great blue yonder!\n");
    printf("2. LAND - Come back down to Earth with grace!\n");
    printf("3. MOVE_LEFT - Charley Chaplin style, drift left!\n");
    printf("4. MOVE_RIGHT - Like a bird, just right!\n");
    printf("5. MOVE_UP - Up, up, and away like a balloon!\n");
    printf("6. MOVE_DOWN - Let’s take a gentle dive!\n");
    printf("7. SPIN - Twirl around like a ballerina!\n");
    printf("8. DANCE - Make that drone boogie on the air!\n");
    printf("9. GOODBYE - End this aeronautical adventure!\n");
    printf("Just type your command (case insensitive, please!).\n\n");
}

void executeCommand(Commands command) {
    static int droneHeight = DRONE_HEIGHT;

    switch(command) {
        case TAKE_OFF:
            printf("The drone has taken off!\n");
            droneHeight += 10;
            break;
        case LAND:
            printf("The drone is landing...\n");
            droneHeight = DRONE_HEIGHT;
            printf("Drone has landed successfully! No bruises!\n");
            break;
        case MOVE_LEFT:
            printf("The drone is moving left! Watch out for trees!\n");
            break;
        case MOVE_RIGHT:
            printf("The drone is moving right! Maybe it spotted a snack?\n");
            break;
        case MOVE_UP:
            printf("Ascending! Up to the skies we go!\n");
            droneHeight += 5;
            break;
        case MOVE_DOWN:
            printf("Descending! Let's gently kiss the clouds!\n");
            droneHeight -= 5;
            if (droneHeight < 0) droneHeight = 0; // Ground level
            break;
        case SPIN:
            printf("Doing a little spin! Whoa, don’t get dizzy!\n");
            break;
        case DANCE:
            printf("Dancing like no one’s watching! Go drone, Go!\n");
            break;
        case GOODBYE:
            printf("Thank you for flying with Crazy Drone Remote!\n");
            exit(0);
        default:
            printf("Unknown command! Did you just invent a new one?\n");
            break;
    }

    printf("Current height: %d meters. - Watch out below!\n", droneHeight);
}

Commands getCommand() {
    char command[MAX_COMMAND_LENGTH];
    fgets(command, sizeof(command), stdin);
    
    // Remove newline character from input
    command[strcspn(command, "\n")] = 0;
    
    if (strcasecmp(command, "TAKE_OFF") == 0) return TAKE_OFF;
    if (strcasecmp(command, "LAND") == 0) return LAND;
    if (strcasecmp(command, "MOVE_LEFT") == 0) return MOVE_LEFT;
    if (strcasecmp(command, "MOVE_RIGHT") == 0) return MOVE_RIGHT;
    if (strcasecmp(command, "MOVE_UP") == 0) return MOVE_UP;
    if (strcasecmp(command, "MOVE_DOWN") == 0) return MOVE_DOWN;
    if (strcasecmp(command, "SPIN") == 0) return SPIN;
    if (strcasecmp(command, "DANCE") == 0) return DANCE;
    if (strcasecmp(command, "GOODBYE") == 0) return GOODBYE;

    return -1; // unknown command
}

int main() {
    displayInstructions();
    
    while (1) {
        printf("Please enter a command: ");
        Commands cmd = getCommand();
        executeCommand(cmd);
        
        // Simulates a waiting period for the drone to process commands
        sleep(1);
    }

    return 0;
}