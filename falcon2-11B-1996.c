//Falcon2-11B DATASET v1.0 Category: Text-Based Adventure Game ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    char command[100];
    int x = 0, y = 0;
    char direction[2] = {0, 0};

    puts("Welcome to the Magical Forest Adventure!");
    puts("You find yourself standing at the entrance to the forest.");
    puts("What do you want to do?");

    while (1) {
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = '\0';

        if (strcmp(command, "quit") == 0) {
            puts("Thanks for playing!");
            exit(0);
        }

        if (strcmp(command, "look") == 0) {
            puts("You are standing in a dense forest.");
            puts("To the north, you see a narrow path winding through the trees.");
            puts("To the south, you see a small clearing.");
            puts("What do you want to do?");
        }

        if (strcmp(command, "take") == 0) {
            fgets(command, sizeof(command), stdin);
            command[strcspn(command, "\n")] = '\0';

            if (strcmp(command, "axe") == 0) {
                puts("You pick up the axe.");
                puts("What do you want to do?");
            } else if (strcmp(command, "sword") == 0) {
                puts("You pick up the sword.");
                puts("What do you want to do?");
            } else if (strcmp(command, "potion") == 0) {
                puts("You pick up the potion.");
                puts("What do you want to do?");
            } else {
                puts("You cannot take that.");
                puts("What do you want to do?");
            }
        }

        if (strcmp(command, "go") == 0) {
            fgets(command, sizeof(command), stdin);
            command[strcspn(command, "\n")] = '\0';

            if (strcmp(command, "north") == 0) {
                puts("You walk north into the forest.");
                puts("You come across a clearing with a stream running through it.");
                puts("What do you want to do?");
            } else if (strcmp(command, "south") == 0) {
                puts("You walk south into the forest.");
                puts("You come across a small clearing with a fire pit.");
                puts("What do you want to do?");
            } else {
                puts("You cannot go that way.");
                puts("What do you want to do?");
            }
        }

        if (strcmp(command, "talk") == 0) {
            fgets(command, sizeof(command), stdin);
            command[strcspn(command, "\n")] = '\0';

            if (strcmp(command, "wolf") == 0) {
                puts("The wolf growls and bares its teeth.");
                puts("What do you want to do?");
            } else if (strcmp(command, "bear") == 0) {
                puts("The bear roars and charges at you.");
                puts("What do you want to do?");
            } else {
                puts("You cannot talk to that.");
                puts("What do you want to do?");
            }
        }

        if (strcmp(command, "north") == 0) {
            if (x == 0 && y == 0) {
                puts("You walk north into the forest.");
                puts("You come across a clearing with a stream running through it.");
                puts("What do you want to do?");
            } else if (x == 0 && y == 1) {
                puts("You cannot go that way.");
                puts("What do you want to do?");
            } else {
                puts("You cannot go that way.");
                puts("What do you want to do?");
            }
        }

        if (strcmp(command, "south") == 0) {
            if (x == 0 && y == 0) {
                puts("You walk south into the forest.");
                puts("You come across a small clearing with a fire pit.");
                puts("What do you want to do?");
            } else if (x == 0 && y == 1) {
                puts("You cannot go that way.");
                puts("What do you want to do?");
            } else {
                puts("You cannot go that way.");
                puts("What do you want to do?");
            }
        }

        if (strcmp(command, "wolf") == 0) {
            if (x == 0 && y == 0) {
                puts("The wolf growls and bares its teeth.");
                puts("What do you want to do?");
            } else if (x == 0 && y == 1) {
                puts("You cannot talk to that.");
                puts("What do you want to do?");
            } else {
                puts("You cannot talk to that.");
                puts("What do you want to do?");
            }
        }

        if (strcmp(command, "bear") == 0) {
            if (x == 0 && y == 0) {
                puts("The bear roars and charges at you.");
                puts("What do you want to do?");
            } else if (x == 0 && y == 1) {
                puts("You cannot talk to that.");
                puts("What do you want to do?");
            } else {
                puts("You cannot talk to that.");
                puts("What do you want to do?");
            }
        }

        if (strcmp(command, "exit") == 0) {
            puts("You have escaped the forest.");
            puts("Thanks for playing!");
            exit(0);
        }
    }
}