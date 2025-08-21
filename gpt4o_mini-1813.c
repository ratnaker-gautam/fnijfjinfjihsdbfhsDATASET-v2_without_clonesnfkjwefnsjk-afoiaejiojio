//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <signal.h>

#define MAX_COMMAND_LEN 100

// Characters of our tale
typedef struct Character {
    char* name;
    char* action;
} Character;

// Two star-crossed lovers in our story
Character romeo = {"Romeo", "commands the drone"};
Character juliet = {"Juliet", "navigates the skies"};

// Function prototypes
void execute_command(const char* command);
void signal_handler(int signal);
void show_drone_status();

// The tragic unfold of aerial romance
void execute_command(const char* command) {
    if (strcmp(command, "takeoff") == 0) {
        printf("The drone ascends, leaving ground below, as %s %s.\n", romeo.name, romeo.action);
    } else if (strcmp(command, "land") == 0) {
        printf("The drone gently descends, as %s wishes to see its beauty on earth again.\n", juliet.name);
    } else if (strcmp(command, "move left") == 0) {
        printf("The drone glides left, echoing %s's desire for freedom in the air.\n", romeo.name);
    } else if (strcmp(command, "move right") == 0) {
        printf("The drone sways right, aligning with the heart's yearning, as %s navigates.\n", juliet.name);
    } else if (strcmp(command, "hover") == 0) {
        printf("The drone hovers, like time suspended in their tragic love.\n");
    } else {
        printf("A void in communication! Such a command is unknown to the lovers.\n");
    }
}

// A signal to stop the program when the time comes
void signal_handler(int signal) {
    exit(0);
}

// A narrative of the drone's state
void show_drone_status() {
    printf("As the winds whisper, the drone remains aloft, a sentinel in their saga.\n");
}

int main() {
    signal(SIGINT, signal_handler);
    
    char command[MAX_COMMAND_LEN];

    printf("In fair Verona where we lay our scene...\n");
    printf("Enter commands to control the drone: (takeoff, land, move left, move right, hover)\n");

    while (1) {
        printf("%s, with love, what dost thou command? ", romeo.name);
        fgets(command, sizeof(command), stdin);
        
        // Remove newline character from input
        command[strcspn(command, "\n")] = 0;

        // Execute the command
        execute_command(command);

        // At some moment, they look at each other
        if (strcmp(command, "hover") == 0) {
            show_drone_status();
            usleep(2000000); // Pause before next command
        } else {
            usleep(1000000); // Allow a brief pause to allow for heartfelt contemplation
        }
    }
    return 0;
}