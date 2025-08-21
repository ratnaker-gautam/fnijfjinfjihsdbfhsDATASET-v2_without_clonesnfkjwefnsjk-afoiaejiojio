//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 100

void printWelcome() {
    printf("\nWelcome to the \"Mystical Forest Adventure!\"\n");
    printf("Prepare yourself for an epic journey where \n");
    printf("bravery and wit lead to untold treasures and \n");
    printf("mysterious creatures! Will you conquer the forest?\n\n");
}

void printInstructions() {
    printf("Instructions:\n");
    printf("You will make choices by typing option numbers. \n");
    printf("Your adventure awaits!\n\n");
}

void encounterMonster() {
    printf("A wild monster appears!\n");
    printf("You can:\n");
    printf("1. Fight the monster\n");
    printf("2. Run away\n");
}

void encounterTreasure() {
    printf("You stumble across a hidden treasure chest!\n");
    printf("Do you want to:\n");
    printf("1. Open the chest\n");
    printf("2. Leave it alone\n");
}

void encounterNothing() {
    printf("It's a quiet, calm area. You feel a sense of peace.\n");
    printf("Do you want to:\n");
    printf("1. Rest here\n");
    printf("2. Move on\n");
}

int main() {
    char name[MAX_LENGTH];
    char choice[MAX_LENGTH];
    int event;
    srand(time(NULL));

    printWelcome();
    
    printf("Enter your adventurous name: ");
    fgets(name, MAX_LENGTH, stdin);
    name[strcspn(name, "\n")] = 0; // Remove new line character

    printInstructions();

    while (1) {
        event = rand() % 3; // Random event: 0 = monster, 1 = treasure, 2 = nothing
        switch (event) {
            case 0:
                encounterMonster();
                printf("What do you choose? ");
                fgets(choice, MAX_LENGTH, stdin);
                if (choice[0] == '1') {
                    printf("You bravely fight the monster and emerge victorious!\n");
                } else {
                    printf("You wisely run away and live to explore another day!\n");
                }
                break;
            case 1:
                encounterTreasure();
                printf("What do you choose? ");
                fgets(choice, MAX_LENGTH, stdin);
                if (choice[0] == '1') {
                    printf("You open the chest and find gold coins!\n");
                } else {
                    printf("You leave the chest and continue your adventure!\n");
                }
                break;
            case 2:
                encounterNothing();
                printf("What do you choose? ");
                fgets(choice, MAX_LENGTH, stdin);
                if (choice[0] == '1') {
                    printf("You close your eyes and enjoy the silence for a while.\n");
                } else {
                    printf("You continue to wander deeper into the forest!\n");
                }
                break;
        }

        printf("\nDo you want to keep adventuring? (yes/no): ");
        fgets(choice, MAX_LENGTH, stdin);
        if (strncmp(choice, "no", 2) == 0) {
            printf("Thank you for playing, brave adventurer %s! Until next time!\n", name);
            break;
        } else {
            printf("\nGreat! Let's continue your adventure!\n\n");
        }
    }

    return 0;
}