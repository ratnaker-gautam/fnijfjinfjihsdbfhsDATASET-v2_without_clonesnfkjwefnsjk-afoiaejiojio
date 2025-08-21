//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ELEMENT_COUNT 10

typedef struct {
    char name[20];
    char symbol[3];
    int atomic_number;
    char description[256];
} Element;

Element periodicTable[ELEMENT_COUNT] = {
    {"Hydrogen", "H", 1, "Colorless, odorless gas. Lightest element."},
    {"Helium", "He", 2, "Noble gas. Doesn't easily react."},
    {"Lithium", "Li", 3, "Soft metal, used in batteries."},
    {"Beryllium", "Be", 4, "High strength-to-weight metal."},
    {"Boron", "B", 5, "Used in glass and ceramics."},
    {"Carbon", "C", 6, "Foundation of life, forms organic compounds."},
    {"Nitrogen", "N", 7, "Makes up 78% of Earth’s atmosphere."},
    {"Oxygen", "O", 8, "Crucial for respiration."},
    {"Fluorine", "F", 9, "Most reactive element, used in toothpaste."},
    {"Neon", "Ne", 10, "Monatomic gas, produces bright lights."}
};

void greetUser(char *username) {
    printf("Welcome to the Paranoid Periodic Table Quiz, %s!\n", username);
    printf("Trust no one! Verify every answer carefully.\n");
}

void shuffleElements(Element *elements, int count) {
    srand(time(NULL));
    for (int i = count - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Element temp = elements[i];
        elements[i] = elements[j];
        elements[j] = temp;
    }
}

int askQuestion(int index) {
    printf("Question %d: What is the symbol of %s?\n", index + 1, periodicTable[index].name);
    char answer[3];
    scanf("%2s", answer);

    if (strcasecmp(answer, periodicTable[index].symbol) == 0) {
        printf("Correct! But can you really trust it?\n\n");
        return 1;
    } else {
        printf("Wrong! Here's a hint: %s\n\n", periodicTable[index].description);
        return 0;
    }
}

void playQuiz() {
    int score = 0;
    shuffleElements(periodicTable, ELEMENT_COUNT);

    for (int i = 0; i < ELEMENT_COUNT; i++) {
        score += askQuestion(i);
    }

    printf("Your final score: %d out of %d\n", score, ELEMENT_COUNT);
    printf("But remember, scores can be misleading... Always check your sources.\n");
}

int main() {
    char username[30];

    printf("Enter your username: ");
    scanf("%29s", username);

    greetUser(username);
    playQuiz();

    printf("The quiz has ended. Would you like to play again? (yes/no): ");
    char playAgain[4];
    scanf("%3s", playAgain);

    while (strcasecmp(playAgain, "yes") == 0) {
        playQuiz();
        printf("The quiz has ended. Would you like to play again? (yes/no): ");
        scanf("%3s", playAgain);
    }

    printf("Goodbye! But remember, trust no one.\n");
    return 0;
}