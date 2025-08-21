//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KINGDOM_SIZE 100
#define MAX_NAME_LENGTH 50

// Structure to store information about a knight
typedef struct {
    char name[MAX_NAME_LENGTH];
    char kingdom[KINGDOM_SIZE][50];
} knight_t;

// Function to print the knights' names and kingdoms
void print_knights(knight_t *knights) {
    int i, j;
    for (i = 0; i < KINGDOM_SIZE; i++) {
        printf("In the kingdom of %s, there are the following knights:\n", knights[i].kingdom);
        for (j = 0; j < MAX_NAME_LENGTH; j++) {
            printf(" - %c%s", knights[i].name[j], (j < strlen(knights[i].name)) ? " " : "\n");
        }
    }
}

// Function to add a knight to a kingdom
void add_knight(knight_t *knights, char kingdom[KINGDOM_SIZE][50], char name[MAX_NAME_LENGTH]) {
    int i, j;
    for (i = 0; i < KINGDOM_SIZE; i++) {
        if (strcmp(knights[i].kingdom, kingdom) == 0) {
            // Knight already in this kingdom, add name to list
            for (j = 0; j < MAX_NAME_LENGTH; j++) {
                if (knights[i].name[j] == '\0') {
                    knights[i].name[j] = name[j];
                    break;
                }
            }
            if (j == MAX_NAME_LENGTH) {
                // Knight's name too long, ignore addition
                return;
            }
            break;
        }
    }
    // Knight not in this kingdom, add to end of list
    strcpy(knights[i].kingdom, kingdom);
    strcpy(knights[i].name, name);
}

// Function to remove a knight from a kingdom
void remove_knight(knight_t *knights, char kingdom[KINGDOM_SIZE][50], char name[MAX_NAME_LENGTH]) {
    int i, j;
    for (i = 0; i < KINGDOM_SIZE; i++) {
        if (strcmp(knights[i].kingdom, kingdom) == 0) {
            // Find the knight's name in this kingdom
            for (j = 0; j < MAX_NAME_LENGTH; j++) {
                if (strcmp(knights[i].name, name) == 0) {
                    break;
                }
            }
            if (j == MAX_NAME_LENGTH) {
                // Knight not found, ignore removal
                return;
            }
            // Remove the knight's name from the list
            for (; j < strlen(knights[i].name); j++) {
                knights[i].name[j] = knights[i].name[j + 1];
            }
            knights[i].name[strlen(knights[i].name) - 1] = '\0';
            break;
        }
    }
    if (i == KINGDOM_SIZE) {
        // Knight not found, ignore removal
        return;
    }
}

int main() {
    knight_t knights[KINGDOM_SIZE];
    char kingdom[KINGDOM_SIZE][50];
    char name[MAX_NAME_LENGTH];

    // Initialize knights and kingdoms
    for (int i = 0; i < KINGDOM_SIZE; i++) {
        strcpy(knights[i].kingdom, "Unassigned");
        strcpy(knights[i].name, "");
    }

    // Add knights to kingdoms
    add_knight(knights, "Kingdom of the Brave", "Sir Cedric");
    add_knight(knights, "Kingdom of the Wise", "Sir Lancelot");
    add_knight(knights, "Kingdom of the Loyal", "Sir Gawain");

    // Remove knights from kingdoms
    remove_knight(knights, "Kingdom of the Brave", "Sir Cedric");
    remove_knight(knights, "Kingdom of the Loyal", "Sir Gawain");

    // Print knights and kingdoms
    print_knights(knights);

    return 0;
}