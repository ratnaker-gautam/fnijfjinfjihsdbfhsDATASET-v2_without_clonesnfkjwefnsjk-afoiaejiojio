//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 100

void display_intro();
void display_room(int room);
void wait_for_input();

typedef struct {
    int visited;
    char description[MAX_INPUT];
    void (*interaction)(void);
} Room;

void room1_interaction() {
    printf("You found a mysterious key on the table.\n");
}

void room2_interaction() {
    printf("You see a locked chest here. Maybe that key you found can open it.\n");
}

void room3_interaction() {
    printf("A secret passage opens up, revealing a treasure!\n");
}

Room rooms[] = {
    {0, "You are in a dimly lit room filled with cobwebs. There's a door to the north.", room1_interaction},
    {0, "You enter a room filled with treasures, but there's a locked chest.", room2_interaction},
    {0, "You have discovered an ancient library. The room is full of books.", room3_interaction},
    {0, "You find yourself back at the entrance of the castle. What will you do?", NULL}
};

void display_intro() {
    printf("Welcome to the Mysterious Castle Adventure!\n");
    printf("Explore the castle, solve puzzles and find treasures.\n");
}

void display_room(int room) {
    printf("\nRoom Description: %s\n", rooms[room].description);
    
    if (rooms[room].interaction != NULL) {
        rooms[room].interaction();
    }
}

void wait_for_input() {
    char input[MAX_INPUT];
    printf("\nPress Enter to continue...\n");
    fgets(input, MAX_INPUT, stdin);
}

int main() {
    int current_room = 0;
    char command[MAX_INPUT];

    display_intro();
    
    while (1) {
        display_room(current_room);

        printf("\nWhat do you want to do? (go north, check treasures, leave)\n");
        fgets(command, MAX_INPUT, stdin);
        strtok(command, "\n"); // Remove newline character from input

        if (strcmp(command, "go north") == 0) {
            if (current_room < 3) {
                current_room++;
            } else {
                printf("You can't go further north!\n");
            }
        } else if (strcmp(command, "check treasures") == 0) {
            if (current_room == 1 && rooms[current_room].visited == 0) {
                printf("The chest is locked, but you have a key!\n");
                rooms[current_room].visited = 1; // Mark this room as visited
            } else if (current_room == 1 && rooms[current_room].visited == 1) {
                printf("The chest was already checked, nothing new.\n");
            } else {
                printf("There are no treasures to check here.\n");
            }
        } else if (strcmp(command, "leave") == 0) {
            printf("You decide to leave the castle. Game over!\n");
            break;
        } else {
            printf("Invalid command. Try again.\n");
        }

        wait_for_input();
    }
    
    return 0;
}