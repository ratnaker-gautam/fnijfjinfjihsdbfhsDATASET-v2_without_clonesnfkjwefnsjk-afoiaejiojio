//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/select.h>
#include <fcntl.h>
#include <time.h>

#define MAX_INPUT 100

typedef struct {
    const char *description;
    const char *options[3];
    int nextRoom[3];
} Room;

Room rooms[] = {
    {"You stand at the edge of a mystical forest. Paths lead north, south, and east.",
        {"Go north", "Go south", "Go east"},
        {1, 2, 3}},
    {"You are in a tranquil glade filled with flowers. The only exit is back south.",
        {"Go south", "", ""},
        {0, -1, -1}},
    {"You encounter a bubbling brook. You can go back west or try to swim.",
        {"Go west", "Swim", ""},
        {0, -1, -1}},
    {"You see a wise old owl who offers you a riddle. Solve it to proceed.",
        {"Listen to the owl", "Go back", ""},
        {4, 0, -1}},
    {"You've solved the owl's riddle! You can go north into a hidden treasure room.",
        {"Go north", "Go back", ""},
        {5, 3, -1}},
    {"You've found a treasure chest! You win! 🎉",
        {"Exit", "", ""},
        {-1, -1, -1}}
};

int currentRoom = 0;

void displayRoom() {
    printf("%s\n", rooms[currentRoom].description);
    for (int i = 0; i < 3; i++) {
        if (rooms[currentRoom].options[i][0] != '\0') {
            printf("%d: %s\n", i + 1, rooms[currentRoom].options[i]);
        }
    }
}

int getInput(char *buffer, int size) {
    fd_set readfds;
    struct timeval timeout;
    int retval;

    FD_ZERO(&readfds);
    FD_SET(STDIN_FILENO, &readfds);

    timeout.tv_sec = 1;
    timeout.tv_usec = 0;

    retval = select(STDIN_FILENO + 1, &readfds, NULL, NULL, &timeout);
    if (retval == -1) {
        perror("select()");
        return -1;
    } else if (retval) {
        fgets(buffer, size, stdin);
        buffer[strcspn(buffer, "\n")] = 0; // Remove newline
        return 0; // Input received
    }
    return 1; // No input
}

void processInput(char *input) {
    if (strlen(input) == 0) return;

    int choice = atoi(input);
    if (choice > 0 && choice <= 3 && rooms[currentRoom].nextRoom[choice - 1] != -1) {
        currentRoom = rooms[currentRoom].nextRoom[choice - 1];
    } else {
        printf("Invalid choice. Please try again.\n");
    }
}

int main() {
    char input[MAX_INPUT];
    printf("Welcome to the Mystical Forest Adventure!\n");

    while (currentRoom != -1) {
        displayRoom();

        if (getInput(input, MAX_INPUT) == 0) {
            processInput(input);
        } else {
            printf("Waiting for input...\n");
        }

        printf("\n");
        usleep(500000); // Wait for half a second to simulate game delay
    }

    printf("Thank you for playing! Goodbye!\n");
    return 0;
}