//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100

void intro() {
    printf("***********************************************\n");
    printf("* Welcome to the Mystic Forest Adventure!    *\n");
    printf("* Your choices will guide your journey.       *\n");
    printf("***********************************************\n");
}

void forestPath() {
    char choice[MAX_LENGTH];

    printf("You find yourself standing at the edge of a mystical forest.\n");
    printf("You can go left towards the shimmering river, or right towards the dark cave.\n");
    printf("Type 'left' to go to the river or 'right' to enter the cave: ");
    fgets(choice, sizeof(choice), stdin);
    choice[strcspn(choice, "\n")] = 0; // Removing trailing newline

    if (strcmp(choice, "left") == 0) {
        printf("You walk towards the shimmering river, the sound of flowing water calming your soul.\n");
        printf("Suddenly, a friendly river sprite appeared!\n");
        printf("Type 'talk' to chat with the sprite or 'leave' to continue your journey: ");
        fgets(choice, sizeof(choice), stdin);
        choice[strcspn(choice, "\n")] = 0;

        if (strcmp(choice, "talk") == 0) {
            printf("The sprite smiles at you and grants you a magical wish.\n");
            printf("What will you wish for? Type 'strength' for strength or 'wisdom' for wisdom: ");
            fgets(choice, sizeof(choice), stdin);
            choice[strcspn(choice, "\n")] = 0;

            if (strcmp(choice, "strength") == 0) {
                printf("You are blessed with immense strength! You can conquer any challenge ahead.\n");
            } else if (strcmp(choice, "wisdom") == 0) {
                printf("You gain great wisdom, allowing you to solve any puzzle you encounter.\n");
            } else {
                printf("The sprite looks confused. The moment passes.\n");
            }
        } else {
            printf("You wave goodbye to the river sprite and continue along the riverbank.\n");
        }
    } else if (strcmp(choice, "right") == 0) {
        printf("You step into the dark cave, where shadows dance on the walls.\n");
        printf("You hear something moving in the darkness!\n");
        printf("Type 'investigate' to check it out or 'run' to escape: ");
        fgets(choice, sizeof(choice), stdin);
        choice[strcspn(choice, "\n")] = 0;

        if (strcmp(choice, "investigate") == 0) {
            printf("You muster your courage and approach the noise.\n");
            printf("It's a lost treasure chest! Open it? Type 'yes' to open or 'no' to leave: ");
            fgets(choice, sizeof(choice), stdin);
            choice[strcspn(choice, "\n")] = 0;

            if (strcmp(choice, "yes") == 0) {
                printf("Inside, you find gold coins and a sparkling gem!\n");
                printf("You've acquired great wealth!\n");
            } else {
                printf("You wisely decide to leave the treasure, it's better to be safe.\n");
            }
        } else {
            printf("You sprint back to the safety of the forest path, your heart racing.\n");
        }
    } else {
        printf("You stand confused, lost in your thoughts as the woodland animals gaze at you curiously.\n");
    }
}

int main() {
    intro();
    forestPath();
    
    printf("Thank you for playing the Mystic Forest Adventure!\n");
    return 0;
}