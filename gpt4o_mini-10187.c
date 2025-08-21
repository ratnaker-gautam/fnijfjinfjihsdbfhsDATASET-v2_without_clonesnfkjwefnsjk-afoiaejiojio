//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 100

void display_intro();
void forest_path();
void lake_scene();
void cave_scene();
void main_menu();

int main() {
    display_intro();
    main_menu();
    return 0;
}

void display_intro() {
    printf("===================================\n");
    printf("          WELCOME TO THE           \n");
    printf("       MYSTERIOUS FOREST          \n");
    printf("===================================\n");
    printf("You find yourself in a dark forest.\n");
    printf("Adventure awaits, but be careful!\n");
    printf("===================================\n\n");
}

void main_menu() {
    char choice[MAX_INPUT];

    while (1) {
        printf("What would you like to do?\n");
        printf("1. Go deeper into the forest\n");
        printf("2. Leave the forest\n");
        printf("Enter your choice: ");
        fgets(choice, MAX_INPUT, stdin);

        if (strcmp(choice, "1\n") == 0) {
            forest_path();
            break;  // Exit the loop after choosing an option
        } else if (strcmp(choice, "2\n") == 0) {
            printf("You have left the forest. Game Over!\n");
            exit(0);
        } else {
            printf("Invalid choice! Please try again.\n\n");
        }
    }
}

void forest_path() {
    char choice[MAX_INPUT];

    printf("\nYou venture deeper into the forest. The trees are dense, ");
    printf("and the air is filled with mysterious sounds.\n\n");
    printf("You come to a fork in the road.\n");
    printf("1. Take the left path towards the lake\n");
    printf("2. Take the right path towards the cave\n");
    printf("Enter your choice: ");
    fgets(choice, MAX_INPUT, stdin);

    if (strcmp(choice, "1\n") == 0) {
        lake_scene();
    } else if (strcmp(choice, "2\n") == 0) {
        cave_scene();
    } else {
        printf("Invalid choice! You stand there confused...\n");
        forest_path();
    }
}

void lake_scene() {
    char choice[MAX_INPUT];

    printf("\nYou arrive at a serene lake, the water is clear and still.\n");
    printf("You notice something shimmering beneath the surface...\n\n");
    printf("1. Try to fish it out\n");
    printf("2. Sit by the lake and relax\n");
    printf("3. Go back to the forest path\n");
    printf("Enter your choice: ");
    fgets(choice, MAX_INPUT, stdin);

    if (strcmp(choice, "1\n") == 0) {
        printf("You fish out a magical amulet! You feel powerful.\n");
        printf("You decide to leave the forest, with the amulet in hand. You win!\n");
    } else if (strcmp(choice, "2\n") == 0) {
        printf("You relax by the lake and enjoy the peaceful surroundings.\n");
        printf("Eventually, you realize it’s time to go home. Game Over!\n");
    } else if (strcmp(choice, "3\n") == 0) {
        forest_path();
    } else {
        printf("Invalid choice! You remain by the lake...\n");
        lake_scene();
    }
}

void cave_scene() {
    char choice[MAX_INPUT];

    printf("\nYou enter a dark cave. The walls are damp and mossy.\n");
    printf("You hear echoes in the distance...\n\n");
    printf("1. Explore deeper into the cave\n");
    printf("2. Look for treasure\n");
    printf("3. Go back to the forest path\n");
    printf("Enter your choice: ");
    fgets(choice, MAX_INPUT, stdin);

    if (strcmp(choice, "1\n") == 0) {
        printf("You venture too far and get lost in the caves.\n");
        printf("After hours of wandering, you collapse from exhaustion.\n");
        printf("Game Over!\n");
    } else if (strcmp(choice, "2\n") == 0) {
        printf("You find a chest filled with ancient coins! You've struck it rich!\n");
        printf("You leave the forest with your treasure. You win!\n");
    } else if (strcmp(choice, "3\n") == 0) {
        forest_path();
    } else {
        printf("Invalid choice! You stumble around aimlessly...\n");
        cave_scene();
    }
}