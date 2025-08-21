//Falcon2-11B DATASET v1.0 Category: Text-Based Adventure Game ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void print_room(int x, int y, char* description, char* exit_commands[]);
void move_to(int x, int y);
void move_away(int x, int y);
void print_help();

int main() {
    char command[100];
    char description[200];
    int x, y;
    char exit_commands[5][100];

    x = 0;
    y = 0;

    printf("Welcome to the Adventure!\n");
    printf("You are standing in the middle of a dark forest.\n");
    printf("There is a road leading north and a path to the east.\n");
    printf("Type 'help' to view commands.\n");

    while (1) {
        printf("Where do you want to go? ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = '\0';

        if (strcmp(command, "help") == 0) {
            print_help();
        } else if (strcmp(command, "north") == 0) {
            move_to(x, y + 1);
        } else if (strcmp(command, "east") == 0) {
            move_to(x + 1, y);
        } else if (strcmp(command, "south") == 0) {
            move_away(x, y - 1);
        } else if (strcmp(command, "west") == 0) {
            move_away(x - 1, y);
        } else if (strcmp(command, "quit") == 0) {
            printf("Goodbye!\n");
            return 0;
        } else {
            printf("I don't understand that command. Type 'help' for a list of commands.\n");
        }

        printf("\n");

        if (x == 0 && y == 0) {
            printf("You are standing in the middle of a dark forest.\n");
            printf("There is a road leading north and a path to the east.\n");
        } else {
            sprintf(description, "You are in a %s.\n", (x == 0 && y == 0)? "dark forest" : "forest");
            printf("%s\n", description);
        }

        if (x == 0 && y == 0) {
            sprintf(exit_commands[0], "north");
            sprintf(exit_commands[1], "east");
        } else if (x == 0 && y == 1) {
            sprintf(exit_commands[0], "east");
        } else if (x == 0 && y == -1) {
            sprintf(exit_commands[0], "west");
        } else if (x == 1 && y == 0) {
            sprintf(exit_commands[0], "north");
        } else if (x == -1 && y == 0) {
            sprintf(exit_commands[0], "south");
        }

        print_room(x, y, description, exit_commands);
    }

    return 0;
}

void print_room(int x, int y, char* description, char* exit_commands[]) {
    printf("You can ");
    for (int i = 0; i < 5; i++) {
        printf("%s ", exit_commands[i]);
    }
    printf(": ");
    printf("%s\n", description);
}

void move_to(int x, int y) {
    if (x == 0 && y == 0) {
        printf("You are already standing in the middle of a dark forest.\n");
    } else if (x == 0 && y == 1) {
        x = 0;
        y = 1;
        printf("You have moved north.\n");
    } else if (x == 0 && y == -1) {
        x = 0;
        y = -1;
        printf("You have moved south.\n");
    } else if (x == 1 && y == 0) {
        x = 1;
        y = 0;
        printf("You have moved north.\n");
    } else if (x == -1 && y == 0) {
        x = -1;
        y = 0;
        printf("You have moved south.\n");
    } else {
        printf("You cannot move in that direction.\n");
    }
}

void move_away(int x, int y) {
    if (x == 0 && y == 0) {
        printf("You are already standing in the middle of a dark forest.\n");
    } else if (x == 0 && y == 1) {
        x = 0;
        y = -1;
        printf("You have moved west.\n");
    } else if (x == 0 && y == -1) {
        x = 0;
        y = 1;
        printf("You have moved east.\n");
    } else if (x == 1 && y == 0) {
        x = -1;
        y = 0;
        printf("You have moved west.\n");
    } else if (x == -1 && y == 0) {
        x = 1;
        y = 0;
        printf("You have moved east.\n");
    } else {
        printf("You cannot move in that direction.\n");
    }
}

void print_help() {
    printf("Commands:\n");
    printf("help - displays this message\n");
    printf("north - move north\n");
    printf("east - move east\n");
    printf("south - move south\n");
    printf("west - move west\n");
    printf("quit - quit the game\n");
}