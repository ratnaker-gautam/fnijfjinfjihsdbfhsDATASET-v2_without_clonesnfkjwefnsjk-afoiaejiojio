//Falcon-180B DATASET v1.0 Category: Text-Based Adventure Game ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function prototypes
void startGame();
void endGame();
void playGame();

int main() {
    srand(time(0)); // Seed the random number generator
    startGame();
    endGame();
    return 0;
}

void startGame() {
    printf("Welcome to the peaceful adventure!\n");
    printf("You find yourself in a beautiful forest.\n");
    printf("The sun is shining and birds are singing.\n");
    printf("What would you like to do?\n");
}

void endGame() {
    printf("Thank you for playing the peaceful adventure!\n");
}

void playGame() {
    char choice;
    int randomNumber;

    printf("Please make a choice:\n");
    printf("1. Explore the forest\n");
    printf("2. Take a nap\n");
    printf("3. Continue your journey\n");
    scanf("%c", &choice);

    switch(choice) {
        case '1':
            printf("As you explore the forest, you come across a serene lake.\n");
            printf("The water is crystal clear and reflects the trees around it.\n");
            printf("You feel a sense of peace and tranquility wash over you.\n");
            break;
        case '2':
            printf("You find a soft patch of grass and lie down for a nap.\n");
            printf("The gentle breeze and warm sun lull you to sleep.\n");
            printf("When you wake up, you feel refreshed and rejuvenated.\n");
            break;
        case '3':
            printf("You continue your journey through the forest.\n");
            printf("As you walk, you come across a family of deer.\n");
            printf("They look at you curiously before bounding off into the woods.\n");
            break;
        default:
            printf("Invalid choice.\n");
    }
}