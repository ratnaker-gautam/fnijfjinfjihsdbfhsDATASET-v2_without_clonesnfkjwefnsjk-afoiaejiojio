//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 100

// Function declarations
void welcomeMessage();
void hauntedHouse();
void firstRoom();
void secondRoom();
void thirdRoom();
void makeChoice(const char *choice_1, const char *choice_2, void (*room1)(), void (*room2)());

int main() {
    welcomeMessage();
    hauntedHouse();

    return 0;
}

// Function to display a welcome message
void welcomeMessage() {
    printf("****************************************\n");
    printf("*        Welcome to the Haunted        *\n");
    printf("*          House Simulator!            *\n");
    printf("****************************************\n");
    printf("Can you survive? Let's find out...\n\n");
}

// Function to start the haunted house experience
void hauntedHouse() {
    printf("You are standing at the entrance of a spooky house...\n");
    firstRoom();
}

// Function representing the first room
void firstRoom() {
    printf("\nYou enter the first room. It's dark and eerie.\n");
    printf("You hear strange noises coming from two doors.\n");
    makeChoice("Left Door", "Right Door", secondRoom, thirdRoom);
}

// Function representing the second room
void secondRoom() {
    printf("\nYou enter the second room. A ghost appears!\n");
    printf("The ghost asks you to solve a riddle...\n");
    printf("What has keys but can't open locks? (Type your answer): ");
    
    char answer[MAX_INPUT];
    fgets(answer, sizeof(answer), stdin);
    answer[strcspn(answer, "\n")] = 0; // Remove newline character
    
    if (strcmp(answer, "piano") == 0) {
        printf("Correct! The ghost grants you safe passage.\n");
        firstRoom(); // Go back to the first room
    } else {
        printf("Wrong answer! The ghost scares you away.\n");
        firstRoom(); // Go back to the first room
    }
}

// Function representing the third room
void thirdRoom() {
    printf("\nYou enter the third room. A treasure chest sits in the corner.\n");
    printf("Will you open it? (y/n): ");
    
    char choice[MAX_INPUT];
    fgets(choice, sizeof(choice), stdin);
    choice[strcspn(choice, "\n")] = 0; // Remove newline character
    
    if (strcmp(choice, "y") == 0) {
        printf("You open the chest and find a huge pile of gold!\n");
        printf("Congratulations! You are rich!\n");
    } else {
        printf("You decide it's too risky and leave the chest alone.\n");
    }
    firstRoom(); // Go back to the first room
}

// Function to facilitate user choices
void makeChoice(const char *choice_1, const char *choice_2, void (*room1)(), void (*room2)()) {
    char choice[MAX_INPUT];
    
    printf("Choose an option:\n");
    printf("1. %s\n", choice_1);
    printf("2. %s\n", choice_2);
    
    fgets(choice, sizeof(choice), stdin);
    choice[strcspn(choice, "\n")] = 0; // Remove newline character
    
    if (strcmp(choice, "1") == 0) {
        room1(); // Proceed to the first selected room
    } else if (strcmp(choice, "2") == 0) {
        room2(); // Proceed to the second selected room
    } else {
        printf("Invalid choice! Please try again.\n");
        makeChoice(choice_1, choice_2, room1, room2); // Retry choice
    }
}