//Falcon2-11B DATASET v1.0 Category: Text-Based Adventure Game ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100
#define MAX_ROOM 10

char rooms[MAX_ROOM][MAX_LENGTH];
char inventory[MAX_LENGTH];
char dirs[4][MAX_LENGTH];
int current_room;

void init_game() {
    printf("Welcome to the Text-Based Adventure Game!\n");
    printf("You are standing in a dark forest.\n");
    printf("There are four directions you can go: north, south, east, and west.\n");
    printf("What direction would you like to go?\n");
}

void process_input() {
    int choice;
    char input[MAX_LENGTH];
    
    printf("Enter your choice (north, south, east, west): ");
    fgets(input, MAX_LENGTH, stdin);
    input[strcspn(input, "\n")] = '\0';
    choice = (int)strtol(input, NULL, 10);
    if (choice < 1 || choice > 4) {
        printf("Invalid direction.\n");
        return;
    }
    
    switch (choice) {
        case 1:
            printf("You go north.\n");
            break;
        case 2:
            printf("You go south.\n");
            break;
        case 3:
            printf("You go east.\n");
            break;
        case 4:
            printf("You go west.\n");
            break;
        default:
            printf("Invalid direction.\n");
            break;
    }
}

void update_rooms() {
    int i;
    
    for (i = 0; i < MAX_ROOM; i++) {
        printf("%s\n", rooms[i]);
    }
}

void update_inventory() {
    printf("Your inventory:\n");
    printf("%s\n", inventory);
}

void update_dirs() {
    int i;
    
    for (i = 0; i < 4; i++) {
        printf("%s\n", dirs[i]);
    }
}

int main() {
    init_game();
    while (1) {
        process_input();
        update_rooms();
        update_inventory();
        update_dirs();
        printf("Do you want to continue playing? (yes/no): ");
        char response[MAX_LENGTH];
        fgets(response, MAX_LENGTH, stdin);
        response[strcspn(response, "\n")] = '\0';
        if (strcmp(response, "yes") == 0 || strcmp(response, "y") == 0) {
            continue;
        } else if (strcmp(response, "no") == 0 || strcmp(response, "n") == 0) {
            return 0;
        } else {
            printf("Invalid input.\n");
        }
    }
}