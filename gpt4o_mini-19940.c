//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_INPUT 100

void intro();
void forest();
void encounter_wolf();
void encounter_old_man();
void explore_cave();
void treasure_room();
void choose_your_path();

int main() {
    srand(time(NULL)); // Seed for random number
    intro();
    forest();
    return 0;
}

void intro() {
    printf("Welcome to 'The Mysterious Forest' Adventure Game!\n");
    printf("You are about to embark on an adventure through a magical, enchanting forest.\n");
    printf("Make your choices wisely, as they will affect the path of your journey.\n");
    printf("Press Enter to continue...\n");
    getchar();
}

void forest() {
    char choice[MAX_INPUT];

    while(1) {
        printf("\nYou find yourself at the edge of a dark forest. Paths lead deeper into the woods.\n");
        printf("What would you like to do?\n");
        printf("1. Enter the forest\n");
        printf("2. Go back home\n");
        printf("Choose an option (1 or 2): ");
        fgets(choice, MAX_INPUT, stdin);
        
        if (strcmp(choice, "1\n") == 0) {
            choose_your_path();
            break;
        } 
        else if (strcmp(choice, "2\n") == 0) {
            printf("You decided to go back home. Adventure ends here.\n");
            exit(0);
        } 
        else {
            printf("Invalid choice, please select again.\n");
        }
    }
}

void choose_your_path() {
    char choice[MAX_INPUT];

    while(1) {
        printf("\nYou have entered the forest. Two paths lay before you:\n");
        printf("1. Follow the sound of rustling leaves\n");
        printf("2. Follow a glowing light in the distance\n");
        printf("Choose your path (1 or 2): ");
        fgets(choice, MAX_INPUT, stdin);

        if (strcmp(choice, "1\n") == 0) {
            encounter_wolf();
            break;
        } 
        else if (strcmp(choice, "2\n") == 0) {
            encounter_old_man();
            break;
        } 
        else {
            printf("Invalid choice, please select again.\n");
        }
    }
}

void encounter_wolf() {
    char choice[MAX_INPUT];

    printf("\nYou chose to follow the rustling leaves.\n");
    printf("Suddenly, a wolf appears in front of you!\n");
    printf("What will you do?\n");
    printf("1. Try to scare the wolf away\n");
    printf("2. Climb a tree for safety\n");
    
    while(1) {
        printf("Choose an option (1 or 2): ");
        fgets(choice, MAX_INPUT, stdin);

        if (strcmp(choice, "1\n") == 0) {
            printf("The wolf is startled but not scared off!\n");
            printf("You must run!\n");
            explore_cave();
            break;
        } 
        else if (strcmp(choice, "2\n") == 0) {
            printf("You climb the tree successfully. The wolf loses interest and wanders away.\n");
            printf("You can now safely explore the forest further.\n");
            forest();
            break;
        } 
        else {
            printf("Invalid choice, please select again.\n");
        }
    }
}

void encounter_old_man() {
    char choice[MAX_INPUT];

    printf("\nYou followed the glowing light and found an old man sitting beside a fire.\n");
    printf("He looks wise and friendly.\n");
    printf("What will you do?\n");
    printf("1. Talk to the old man\n");
    printf("2. Ignore him and continue on your way\n");

    while(1) {
        printf("Choose an option (1 or 2): ");
        fgets(choice, MAX_INPUT, stdin);
        
        if (strcmp(choice, "1\n") == 0) {
            printf("The old man tells you about a hidden treasure in a cave nearby.\n");
            explore_cave();
            break;
        } 
        else if (strcmp(choice, "2\n") == 0) {
            printf("You ignore the old man and continue deeper into the forest.\n");
            printf("Perhaps you will meet him again!\n");
            forest();
            break;
        } 
        else {
            printf("Invalid choice, please select again.\n");
        }
    }
}

void explore_cave() {
    char choice[MAX_INPUT];

    printf("\nYou find a hidden cave entrance nearby.\n");
    printf("Do you wish to enter the cave?\n");
    printf("1. Yes\n");
    printf("2. No, I will explore outside\n");

    while(1) {
        printf("Choose an option (1 or 2): ");
        fgets(choice, MAX_INPUT, stdin);
        
        if (strcmp(choice, "1\n") == 0) {
            printf("You bravely enter the cave...\n");
            treasure_room();
            break;
        } 
        else if (strcmp(choice, "2\n") == 0) {
            printf("You chose to explore outside instead. Adventure continues!\n");
            forest();
            break;
        } 
        else {
            printf("Invalid choice, please select again.\n");
        }
    }
}

void treasure_room() {
    printf("\nYou discover a treasure room filled with gold and jewels!\n");
    printf("Congratulations! You have successfully completed your adventure!\n");
}