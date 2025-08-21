//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_QUESTIONS 10

typedef struct {
    char symbol[3];
    char name[20];
    int atomicNumber;
    char options[4][50]; // Four multiple-choice options
    int correctOption;    // Index of the correct option (0-3)
} Element;

Element periodicTable[] = {
    {"H", "Hydrogen", 1, {"H (Hydrogen)", "He (Helium)", "Li (Lithium)", "Be (Beryllium)"}, 0},
    {"He", "Helium", 2, {"H (Hydrogen)", "He (Helium)", "Li (Lithium)", "Ne (Neon)"}, 1},
    {"Li", "Lithium", 3, {"B (Boron)", "Li (Lithium)", "Na (Sodium)", "K (Potassium)"}, 1},
    {"Be", "Beryllium", 4, {"Mg (Magnesium)", "Be (Beryllium)", "Ca (Calcium)", "Zn (Zinc)"}, 1},
    {"B", "Boron", 5, {"C (Carbon)", "B (Boron)", "N (Nitrogen)", "O (Oxygen)"}, 1},
    {"C", "Carbon", 6, {"N (Nitrogen)", "C (Carbon)", "O (Oxygen)", "F (Fluorine)"}, 1},
    {"N", "Nitrogen", 7, {"O (Oxygen)", "F (Fluorine)", "N (Nitrogen)", "Ne (Neon)"}, 2},
    {"O", "Oxygen", 8, {"N (Nitrogen)", "O (Oxygen)", "F (Fluorine)", "Ne (Neon)"}, 1},
    {"F", "Fluorine", 9, {"Cl (Chlorine)", "Ar (Argon)", "F (Fluorine)", "Kr (Krypton)"}, 2},
    {"Ne", "Neon", 10, {"He (Helium)", "Ne (Neon)", "Ar (Argon)", "Kr (Krypton)"}, 1}
};

void shuffleQuestions(Element questions[], int total) {
    srand((unsigned int)time(NULL));
    for (int i = total - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Element temp = questions[i];
        questions[i] = questions[j];
        questions[j] = temp;
    }
}

void displayQuestion(Element e, int questionNumber) {
    printf("Question %d: What is the symbol for %s?\n", questionNumber, e.name);
    for (int i = 0; i < 4; i++) {
        printf("%d. %s\n", i + 1, e.options[i]);
    }
}

int getUserAnswer() {
    int answer;
    printf("Enter your answer (1-4): ");
    scanf("%d", &answer);
    return answer - 1; // Return 0-3 index
}

int main() {
    int score = 0, totalQuestions = 5; // Set number of questions to ask
    char playAgain;

    printf("Welcome to the Periodic Table Quiz!\n\n");

    while (1) {
        shuffleQuestions(periodicTable, sizeof(periodicTable) / sizeof(Element));

        for (int i = 0; i < totalQuestions; i++) {
            displayQuestion(periodicTable[i], i + 1);
            int answer = getUserAnswer();

            if (answer == periodicTable[i].correctOption) {
                printf("Correct!\n\n");
                score++;
            } else {
                printf("Incorrect! The correct answer is: %s\n\n", periodicTable[i].options[periodicTable[i].correctOption]);
            }
        }

        printf("Your total score: %d out of %d\n", score, totalQuestions);
        printf("Would you like to play again? (y/n): ");
        scanf(" %c", &playAgain); // Space before %c to consume any leftover newline character

        if (playAgain == 'n' || playAgain == 'N') {
            printf("Thank you for playing!\n");
            break;
        } else {
            score = 0; // Reset score for a new game
        }
    }

    return 0;
}