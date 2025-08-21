//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 100

void printWelcome() {
    printf("---------------------------------------------------\n");
    printf("         Welcome to the Enchanted Forest!         \n");
    printf("---------------------------------------------------\n");
    printf("You find yourself at the entrance of a mystical forest.\n");
    printf("Adventure awaits! What would you like to do?\n");
}

void printChoices() {
    printf("1. Explore the forest.\n");
    printf("2. Sit by the magical pond.\n");
    printf("3. Climb the ancient tree.\n");
    printf("4. Exit the game.\n");
    printf("Please enter your choice (1-4): ");
}

void exploreForest() {
    printf("You bravely step into the forest, surrounded by tall trees and magical creatures.\n");
    printf("Suddenly, you hear whispers in the wind. Do you:\n");
    printf("1. Follow the whispers.\n");
    printf("2. Turn back.\n");
    
    char input[MAX_INPUT];
    fgets(input, sizeof(input), stdin);
    int choice = atoi(input);
    
    if (choice == 1) {
        printf("You follow the whispers and discover a hidden fairy glade filled with sparkles!\n");
    } else {
        printf("You turn back and return to the entrance, safe but curious what you missed.\n");
    }
}

void sitByPond() {
    printf("You sit by a tranquil pond, watching the reflections of the clouds.\n");
    printf("A wise old turtle approaches you and offers you a riddle. Do you:\n");
    printf("1. Listen to the riddle.\n");
    printf("2. Ignore the turtle and relax.\n");
    
    char input[MAX_INPUT];
    fgets(input, sizeof(input), stdin);
    int choice = atoi(input);
    
    if (choice == 1) {
        printf("The turtle asks: 'What has keys but can't open locks?'\n");
        printf("Can you answer? (type your answer)\n");
        
        fgets(input, sizeof(input), stdin);
        if (strstr(input, "piano") != NULL) {
            printf("Correct! The turtle rewards you with a shiny gem!\n");
        } else {
            printf("Incorrect! The turtle shrugs and slowly walks away.\n");
        }
    } else {
        printf("You ignore the turtle and enjoy the peaceful sounds of nature.\n");
    }
}

void climbTree() {
    printf("You begin to climb the ancient tree, its bark rough against your hands.\n");
    printf("At the top, you see an expansive view of the entire forest. Do you:\n");
    printf("1. Shout out your joy.\n");
    printf("2. Carefully climb back down.\n");
    
    char input[MAX_INPUT];
    fgets(input, sizeof(input), stdin);
    int choice = atoi(input);
    
    if (choice == 1) {
        printf("You shout out in joy, and the forest echoes your happiness. Magical creatures gather to celebrate!\n");
    } else {
        printf("You carefully climb back down and reach the bottom safely. The view was nice but you prefer to explore!\n");
    }
}

int main() {
    char input[MAX_INPUT];
    int playing = 1;

    printWelcome();

    while (playing) {
        printChoices();
        fgets(input, sizeof(input), stdin);
        int choice = atoi(input);

        switch (choice) {
            case 1:
                exploreForest();
                break;
            case 2:
                sitByPond();
                break;
            case 3:
                climbTree();
                break;
            case 4:
                printf("Thank you for playing! The forest will always be here when you're ready for another adventure.\n");
                playing = 0;
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
        printf("\n");
    }
    
    return 0;
}