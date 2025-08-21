//GPT-4o-mini DATASET v1.0 Category: Game ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_LENGTH 100

void welcome_message() {
    printf("===========================================\n");
    printf("  Welcome to the Enchanted Forest Game!   \n");
    printf("===========================================\n");
    printf("You are about to embark on an adventure.\n");
    printf("Make choices wisely to survive and thrive!\n\n");
}

void pause() {
    printf("Press enter to continue...");
    while(getchar() != '\n');  // waits for the user to press enter
}

void exploration() {
    char input[MAX_INPUT_LENGTH];
    printf("You find yourself at the edge of an enchanted forest.\n");
    printf("Do you want to [ENTER] the forest or [LEAVE] it? ");
    fgets(input, MAX_INPUT_LENGTH, stdin);
    input[strcspn(input, "\n")] = 0; // Remove trailing newline

    if (strcasecmp(input, "ENTER") == 0) {
        printf("\nYou bravely enter the forest.\n");
        pause();
        printf("Suddenly, you are faced with two paths: one to the left and one to the right.\n");
        printf("Which path do you choose? [LEFT or RIGHT]: ");
        fgets(input, MAX_INPUT_LENGTH, stdin);
        input[strcspn(input, "\n")] = 0; // Remove trailing newline

        if (strcasecmp(input, "LEFT") == 0) {
            printf("\nYou walk down the left path, feeling a strange presence.\n");
            pause();
            printf("A wise old owl appears before you!\n");
            printf("The owl offers you a choice: [TAKE] a magical gift or [REFUSE] it.\n");
            printf("What do you choose? ");
            fgets(input, MAX_INPUT_LENGTH, stdin);
            input[strcspn(input, "\n")] = 0; // Remove trailing newline

            if (strcasecmp(input, "TAKE") == 0) {
                printf("\nThe owl gives you a magical amulet that grants you wisdom!\n");
                pause();
                printf("You have gained a valuable ally for your journey!\n");
            } else {
                printf("\nYou refuse the gift and the owl vanishes, leaving you with regret.\n");
                pause();
            }

        } else {
            printf("\nYou walk down the right path, only to find a raging river blocking your way.\n");
            pause();
            printf("You try to cross, but it's simply too dangerous. You turn back.\n");
        }

    } else {
        printf("\nYou decide it's best not to venture into the unknown.\n");
        pause();
        printf("You might have avoided danger, but adventure awaits the brave!\n");
    }
}

void farewell_message() {
    printf("\n===========================================\n");
    printf("          Thank you for playing!         \n");
    printf("===========================================\n");
}

int main() {
    welcome_message();
    exploration();
    farewell_message();
    return 0;
}