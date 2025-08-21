//LLAMA2-13B DATASET v1.0 Category: Terminal Based Game ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_INPUT 100
#define MAX_GRAIL_CLUES 10

// Global variables
char name[50];
char quest[50];
int health = 100;
int grail_clues = 0;
int current_room = 0;

// Function prototypes
void init_game();
void handle_input();
void move_north();
void move_south();
void move_east();
void move_west();
void take_item();
void use_item();
void fight_monster();
void win_game();
void lose_game();

// Main game loop
int main() {
    init_game();
    while (1) {
        handle_input();
    }
    return 0;
}

// Initialize game
void init_game() {
    printf("Welcome, brave knight!\n");
    printf("You are on a quest to find the Holy Grail.\n");
    printf("Your name is %s, and your current quest is %s.\n", name, quest);
    printf("You have %d health points left.\n", health);
    printf("You are in room %d.\n", current_room);
    grail_clues = 0;
}

// Handle user input
void handle_input() {
    char input[MAX_INPUT];
    printf("What would you like to do? (n/s/e/w/t/i/u) ");
    fgets(input, MAX_INPUT, stdin);

    // Parse user input
    if (strcmp(input, "n") == 0) {
        move_north();
    } else if (strcmp(input, "s") == 0) {
        move_south();
    } else if (strcmp(input, "e") == 0) {
        move_east();
    } else if (strcmp(input, "w") == 0) {
        move_west();
    } else if (strcmp(input, "t") == 0) {
        take_item();
    } else if (strcmp(input, "i") == 0) {
        use_item();
    } else if (strcmp(input, "u") == 0) {
        win_game();
    } else if (strcmp(input, "l") == 0) {
        lose_game();
    } else {
        printf("Invalid input. Please try again.\n");
    }
}

// Move north
void move_north() {
    current_room++;
    printf("You move north and find yourself in a new room.\n");
    grail_clues = 0;
}

// Move south
void move_south() {
    current_room--;
    printf("You move south and find yourself in a new room.\n");
    grail_clues = 0;
}

// Move east
void move_east() {
    current_room++;
    printf("You move east and find yourself in a new room.\n");
    grail_clues = 0;
}

// Move west
void move_west() {
    current_room--;
    printf("You move west and find yourself in a new room.\n");
    grail_clues = 0;
}

// Take an item
void take_item() {
    printf("You find an %s on the ground.\n", name);
    printf("You now have %d health points left.\n", health);
}

// Use an item
void use_item() {
    printf("You use the %s to heal yourself.\n", name);
    health += 50;
}

// Fight a monster
void fight_monster() {
    printf("You see a %s in front of you.\n", name);
    printf("Do you want to fight it? (y/n) ", name);
    char input[MAX_INPUT];
    fgets(input, MAX_INPUT, stdin);

    if (strcmp(input, "y") == 0) {
        printf("You draw your sword and prepare to fight the %s.\n", name);
        // simulate a fight here
        health -= 20;
        printf("You defeated the %s and gained %d experience points.\n", name, health);
    } else {
        printf("You decide to run away from the %s.\n", name);
        current_room--;
    }
}

// Win the game
void win_game() {
    printf("Congratulations, you found the Holy Grail!\n");
    printf("You have won the game!\n");
}

// Lose the game
void lose_game() {
    printf("You died on your quest to find the Holy Grail.\n");
    printf("You have lost the game!\n");
}