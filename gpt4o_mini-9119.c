//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void print_intro() {
    printf("=================================================\n");
    printf("            WELCOME TO THE MYSTICAL FOREST      \n");
    printf("=================================================\n");
    printf("You find yourself standing at the edge of a vast,\n");
    printf("mysterious forest filled with ancient trees and\n");
    printf("a haunting mist. It is said that deep within the\n");
    printf("woods lies a treasure guarded by mythical creatures.\n");
    printf("Do you have the courage to enter?\n\n");
}

void choose_path() {
    int choice;
    printf("Choose a path to explore:\n");
    printf("1. Follow the shimmering stream\n");
    printf("2. Climb the misty hill\n");
    printf("3. Enter the dark cave\n");
    printf("Enter your choice (1-3): ");
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            follow_stream();
            break;
        case 2:
            climb_hill();
            break;
        case 3:
            enter_cave();
            break;
        default:
            printf("Invalid choice. You hesitate and flee the forest in fear!\n");
            break;
    }
}

void follow_stream() {
    printf("You follow the shimmering stream, its waters sparkling with magic.\n");
    printf("Suddenly, a friendly water sprite appears!\n");
    printf("1. Ask for a favor\n");
    printf("2. Challenge the sprite to a riddle contest\n");
    printf("Enter your choice (1-2): ");
    
    int sprite_choice;
    scanf("%d", &sprite_choice);
    
    if (sprite_choice == 1) {
        printf("The sprite grants you a potion of healing!\n");
        printf("You feel rejuvenated! You can now continue your adventure.\n");
    } else {
        printf("The sprite presents you with a riddle...\n");
        printf("Riddle: I speak without a mouth and hear without ears. I have no body, but I come alive with the wind. What am I?\n");
        char answer[50];
        scanf("%s", answer);
        if (strcmp(answer, "echo") == 0) {
            printf("Correct! The sprite rewards you with a map of the forest!\n");
        } else {
            printf("Incorrect! The sprite sends you back to the forest entrance.\n");
        }
    }
}

void climb_hill() {
    printf("You climb the misty hill and reach its top. The view is breathtaking!\n");
    printf("You spot a giant eagle soaring in the sky.\n");
    printf("1. Try to befriend the eagle\n");
    printf("2. Attempt to catch a ride on the eagle\n");
    printf("Enter your choice (1-2): ");
    
    int eagle_choice;
    scanf("%d", &eagle_choice);

    if (eagle_choice == 1) {
        printf("You call out to the eagle, and it lands beside you.\n");
        printf("The eagle is friendly and agrees to guide you to the treasure!\n");
    } else {
        printf("You jump and grab the eagle's talon!\n");
        printf("The eagle soars high, but you lose your grip and fall to the ground. Ouch!\n");
    }
}

void enter_cave() {
    printf("You cautiously enter the dark cave, the walls glistening with moisture.\n");
    printf("You hear strange noises... something lurks in the shadows.\n");
    printf("1. Light a torch\n");
    printf("2. Venture deeper into the cave\n");
    printf("Enter your choice (1-2): ");
    
    int cave_choice;
    scanf("%d", &cave_choice);

    if (cave_choice == 1) {
        printf("You light a torch, illuminating the cave.\n");
        printf("You discover ancient carvings and treasure chests!\n");
    } else {
        printf("You wander deeper and encounter a sleeping dragon.\n");
        printf("You quickly turn back and escape with your life!\n");
    }
}

int main() {
    srand(time(NULL));
    print_intro();
    choose_path();
    printf("\nThank you for playing! Explore the forest again soon!\n");
    return 0;
}