//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the player's inventory
char inventory[10][50] = {
    "Magnifying glass",
    "Notebook",
    "Pipe",
    "Tobacco",
    "Matches",
    "",
    "",
    "",
    "",
    ""
};

// Define the locations in the game
char locations[10][50] = {
    "Baker Street",
    "221B Baker Street",
    "The Diogenes Club",
    "Scotland Yard",
    "The Reichenbach Falls",
    "",
    "",
    "",
    "",
    ""
};

// Define the suspects in the game
char suspects[10][50] = {
    "James Moriarty",
    "Irene Adler",
    "Mycroft Holmes",
    "Inspector Lestrade",
    "Dr. Watson",
    "",
    "",
    "",
    "",
    ""
};

// Define the clues in the game
char clues[10][50] = {
    "A note written in code",
    "A bloody handkerchief",
    "A torn piece of a map",
    "A fingerprint on a glass",
    "A lock of hair",
    "",
    "",
    "",
    "",
    ""
};

// Define the game's state
int playerLocation = 0;
int playerInventory = 0;
int playerSuspects = 0;
int playerClues = 0;

// Define the game's functions
void printIntro();
void printHelp();
void printInventory();
void printLocations();
void printSuspects();
void printClues();
void printGameState();
void processCommand(char* command);

// Define the game's main function
int main() {
    // Print the game's introduction
    printIntro();

    // Print the game's help menu
    printHelp();

    // Print the game's inventory
    printInventory();

    // Print the game's locations
    printLocations();

    // Print the game's suspects
    printSuspects();

    // Print the game's clues
    printClues();

    // Print the game's state
    printGameState();

    // Get the player's input
    char command[100];
    while (1) {
        printf("> ");
        gets(command);
        processCommand(command);
    }

    return 0;
}

// Define the game's functions

void printIntro() {
    printf("Welcome to Sherlock Holmes: The Case of the Missing Ruby.\n");
    printf("You are Sherlock Holmes, the world's greatest detective.\n");
    printf("A priceless ruby has been stolen from the Tower of London.\n");
    printf("Your job is to find the ruby and bring the thief to justice.\n");
}

void printHelp() {
    printf("Commands:\n");
    printf("  help - Print this help menu.\n");
    printf("  inventory - Print your inventory.\n");
    printf("  locations - Print the list of locations.\n");
    printf("  suspects - Print the list of suspects.\n");
    printf("  clues - Print the list of clues.\n");
    printf("  state - Print the game's state.\n");
    printf("  go [location] - Move to a new location.\n");
    printf("  examine [object] - Examine an object in your inventory or at your current location.\n");
    printf("  talk [suspect] - Talk to a suspect.\n");
    printf("  quit - Quit the game.\n");
}

void printInventory() {
    printf("Inventory:\n");
    for (int i = 0; i < playerInventory; i++) {
        printf("  %s\n", inventory[i]);
    }
}

void printLocations() {
    printf("Locations:\n");
    for (int i = 0; i < 10; i++) {
        if (strlen(locations[i]) > 0) {
            printf("  %s\n", locations[i]);
        }
    }
}

void printSuspects() {
    printf("Suspects:\n");
    for (int i = 0; i < 10; i++) {
        if (strlen(suspects[i]) > 0) {
            printf("  %s\n", suspects[i]);
        }
    }
}

void printClues() {
    printf("Clues:\n");
    for (int i = 0; i < 10; i++) {
        if (strlen(clues[i]) > 0) {
            printf("  %s\n", clues[i]);
        }
    }
}

void printGameState() {
    printf("Game state:\n");
    printf("  Location: %s\n", locations[playerLocation]);
    printf("  Inventory: %s\n", inventory[playerInventory]);
    printf("  Suspects: %s\n", suspects[playerSuspects]);
    printf("  Clues: %s\n", clues[playerClues]);
}

void processCommand(char* command) {
    // Parse the command
    char* verb = strtok(command, " ");
    char* object = strtok(NULL, " ");

    // Execute the command
    if (strcmp(verb, "help") == 0) {
        printHelp();
    } else if (strcmp(verb, "inventory") == 0) {
        printInventory();
    } else if (strcmp(verb, "locations") == 0) {
        printLocations();
    } else if (strcmp(verb, "suspects") == 0) {
        printSuspects();
    } else if (strcmp(verb, "clues") == 0) {
        printClues();
    } else if (strcmp(verb, "state") == 0) {
        printGameState();
    } else if (strcmp(verb, "go") == 0) {
        // Move to a new location
        for (int i = 0; i < 10; i++) {
            if (strcmp(object, locations[i]) == 0) {
                playerLocation = i;
                break;
            }
        }
    } else if (strcmp(verb, "examine") == 0) {
        // Examine an object
        if (strcmp(object, "magnifying glass") == 0) {
            printf("You examine the magnifying glass.\n");
            printf("It is a small, silver magnifying glass with a leather case.\n");
        } else if (strcmp(object, "notebook") == 0) {
            printf("You examine the notebook.\n");
            printf("It is a small, leather-bound notebook with a metal clasp.\n");
        } else if (strcmp(object, "pipe") == 0) {
            printf("You examine the pipe.\n");
            printf("It is a small, wooden pipe with a metal bowl.\n");
        } else if (strcmp(object, "tobacco") == 0) {
            printf("You examine the tobacco.\n");
            printf("It is a small, tin of tobacco.\n");
        } else if (strcmp(object, "matches") == 0) {
            printf("You examine the matches.\n");
            printf("It is a small, box of matches.\n");
        } else {
            printf("You cannot examine that object.\n");
        }
    } else if (strcmp(verb, "talk") == 0) {
        // Talk to a suspect
        for (int i = 0; i < 10; i++) {
            if (strcmp(object, suspects[i]) == 0) {
                printf("You talk to %s.\n", suspects[i]);
                printf("%s says, \"I know nothing about the missing ruby.\"\n", suspects[i]);
                break;
            }
        }
    } else if (strcmp(verb, "quit") == 0) {
        // Quit the game
        exit(0);
    } else {
        printf("I do not understand that command.\n");
    }
}