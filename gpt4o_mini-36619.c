//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_CHARACTERS 5
#define MAX_ACTIONS 3
#define MAX_GRATITUDE_LENGTH 50

typedef struct {
    char name[30];
    char message[50];
    int points;
} Character;

void createCharacters(Character characters[]) {
    strcpy(characters[0].name, "Elder");
    strcpy(characters[0].message, "Thank you for your wisdom!");
    characters[0].points = 10;

    strcpy(characters[1].name, "Child");
    strcpy(characters[1].message, "You make me smile!");
    characters[1].points = 5;

    strcpy(characters[2].name, "Friend");
    strcpy(characters[2].message, "I appreciate your company!");
    characters[2].points = 8;

    strcpy(characters[3].name, "Stranger");
    strcpy(characters[3].message, "Your kindness shines brightly!");
    characters[3].points = 7;

    strcpy(characters[4].name, "Guide");
    strcpy(characters[4].message, "Your gratitude uplifts the world!");
    characters[4].points = 12;
}

void displayWelcomeMessage() {
    printf("Welcome to the Gratitude Quest!\n");
    printf("In this game, you will meet various characters.\n");
    printf("Express your gratitude to score points and complete your journey!\n");
}

void displayCharacterInteraction(Character character) {
    printf("\nYou encounter %s.\n", character.name);
    printf("They say: %s\n", character.message);
    printf("Express gratitude to them to earn %d points!\n", character.points);
}

int main() {
    int totalPoints = 0;
    int numberOfCharacters = 0;
    char input[MAX_GRATITUDE_LENGTH];
    Character characters[MAX_CHARACTERS];

    srand(time(NULL));
    createCharacters(characters);
    displayWelcomeMessage();

    // Main game loop
    while (numberOfCharacters < MAX_CHARACTERS) {
        int characterIndex = rand() % MAX_CHARACTERS;

        // Make sure we do not interact with the same character twice
        if (strlen(characters[characterIndex].name) > 0) {
            displayCharacterInteraction(characters[characterIndex]);
            printf("Type your gratitude: ");
            fgets(input, MAX_GRATITUDE_LENGTH, stdin);
            input[strcspn(input, "\n")] = 0; // Remove newline character

            if (strlen(input) > 0) {
                printf("Thank you for your heartfelt response! You gain %d points.\n", characters[characterIndex].points);
                totalPoints += characters[characterIndex].points;

                // Clear the character's name to avoid repetition
                strcpy(characters[characterIndex].name, "");
            } else {
                printf("You didn't express gratitude!\n");
            }
        }

        numberOfCharacters++;
    }

    printf("\nCongratulations! Your gratitude journey is complete!\n");
    printf("You collected a total of %d points!\n", totalPoints);
    printf("Thank you for spreading positivity! Until next time.\n");

    return 0;
}