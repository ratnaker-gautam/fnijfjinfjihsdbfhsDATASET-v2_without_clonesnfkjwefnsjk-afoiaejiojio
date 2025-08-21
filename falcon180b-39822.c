//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ELEMENTS 118 // The number of elements in the periodic table
#define MAX_ATTEMPTS 5 // The maximum number of attempts for the user to guess the element
#define MIN_ATTEMPTS 1 // The minimum number of attempts for the user to guess the element

typedef struct {
    char name[50]; // The name of the element
    char symbol[3]; // The symbol of the element
} Element;

Element elements[MAX_ELEMENTS]; // An array of elements

// Function to initialize the elements array with the name and symbol of each element
void initElements() {
    for (int i = 0; i < MAX_ELEMENTS; i++) {
        switch(i) {
            case 0:
                strcpy(elements[i].name, "Hydrogen");
                strcpy(elements[i].symbol, "H");
                break;
            case 1:
                strcpy(elements[i].name, "Helium");
                strcpy(elements[i].symbol, "He");
                break;
            // Add more elements here
        }
    }
}

// Function to generate a random element from the elements array
Element getRandomElement() {
    int randomIndex = rand() % MAX_ELEMENTS;
    return elements[randomIndex];
}

// Function to prompt the user for a guess and check if it is correct
int guessElement(Element element) {
    char guess[50];
    printf("Guess the element: ");
    scanf("%s", guess);
    if (strcmp(guess, element.name) == 0) {
        printf("Correct!\n");
        return 1;
    } else {
        printf("Incorrect. The correct element is %s.\n", element.name);
        return 0;
    }
}

// Function to play the game
void playGame() {
    srand(time(NULL)); // Seed the random number generator with the current time
    initElements(); // Initialize the elements array
    int attempts = rand() % MAX_ATTEMPTS + MIN_ATTEMPTS; // Generate a random number of attempts between the minimum and maximum values
    int correctGuesses = 0;
    for (int i = 0; i < attempts; i++) {
        Element element = getRandomElement(); // Get a random element from the elements array
        if (guessElement(element)) { // Prompt the user for a guess and check if it is correct
            correctGuesses++; // Increment the number of correct guesses
        }
    }
    printf("You guessed %d out of %d elements correctly.\n", correctGuesses, attempts);
}

int main() {
    playGame();
    return 0;
}