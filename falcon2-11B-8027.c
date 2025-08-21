//Falcon2-11B DATASET v1.0 Category: Text-Based Adventure Game ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void print_instructions();
void print_start_room();
void print_room_description(char* description);
void print_options();
void print_choice(char* choice);
void print_inventory();
void print_inventory_option(char* option);
void print_inventory_description(char* description);
void print_game_over();
void print_error(char* message);
void print_quit();

int main(void) {
    print_instructions();
    char choice[100];
    char inventory[100];

    while (1) {
        print_start_room();
        print_room_description("You are in a dark room.");
        print_options();
        print_choice("Look around (l), take inventory (i), or quit (q)");
        fgets(choice, sizeof(choice), stdin);
        choice[strcspn(choice, "\n")] = '\0';

        switch (choice[0]) {
            case 'l':
                print_room_description("You see a door to your left.");
                break;
            case 'i':
                print_inventory();
                break;
            case 'q':
                print_quit();
                break;
            default:
                print_error("Invalid choice.");
                break;
        }
    }
    return 0;
}

void print_instructions(void) {
    printf("Welcome to the Text-Based Adventure Game!\n");
    printf("To start the game, enter your name.\n");
    printf("To end the game, type 'quit' at any time.\n");
    printf("Good luck!\n");
}

void print_start_room(void) {
    printf("You find yourself in a dark room. You can see a door to your left.\n");
}

void print_room_description(char* description) {
    printf("%s\n", description);
}

void print_options(void) {
    printf("What do you want to do?\n");
    printf("1. Look around (l)\n");
    printf("2. Take inventory (i)\n");
    printf("3. Quit (q)\n");
}

void print_choice(char* choice) {
    printf("You type '%s' and hit enter.\n", choice);
}

void print_inventory(void) {
    printf("Your inventory:\n");
    printf("1. A flashlight\n");
    printf("2. A map\n");
    printf("3. A key\n");
}

void print_inventory_option(char* option) {
    printf("1. Use %s (u)\n", option);
}

void print_inventory_description(char* description) {
    printf("You have %s in your inventory.\n", description);
}

void print_game_over(void) {
    printf("Game over.\n");
}

void print_error(char* message) {
    printf("%s\n", message);
}

void print_quit(void) {
    printf("Goodbye!\n");
}