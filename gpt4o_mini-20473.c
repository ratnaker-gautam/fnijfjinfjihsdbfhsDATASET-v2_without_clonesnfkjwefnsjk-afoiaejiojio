//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ELEMENTS 10

typedef struct {
    char name[20];
    char symbol[3];
    int atomic_number;
} Element;

Element periodic_table[MAX_ELEMENTS] = {
    {"Hydrogen", "H", 1},
    {"Helium", "He", 2},
    {"Lithium", "Li", 3},
    {"Beryllium", "Be", 4},
    {"Boron", "B", 5},
    {"Carbon", "C", 6},
    {"Nitrogen", "N", 7},
    {"Oxygen", "O", 8},
    {"Fluorine", "F", 9},
    {"Neon", "Ne", 10}
};

void surprise_message() {
    printf("🎉 Surprise! It's time to test your knowledge of the periodic table! 🎉\n\n");
}

void quiz_user() {
    int score = 0;
    int question_count = 0;
    int max_questions = 5;
    srand(time(NULL));

    while (question_count < max_questions) {
        int random_index = rand() % MAX_ELEMENTS;
        Element e = periodic_table[random_index];

        printf("🤔 Question %d: What is the symbol of %s?\n", question_count + 1, e.name);
        char user_answer[3];
        scanf("%2s", user_answer);

        if (strcasecmp(user_answer, e.symbol) == 0) {
            printf("🎉 That's correct! You're amazing! 🎉\n");
            score++;
        } else {
            printf("😱 Oops! The correct answer was: %s. Better luck next time! 😱\n", e.symbol);
        }
        question_count++;
        printf("\n");
    }

    printf("🏆 Your final score is: %d out of %d! 🏆\n", score, max_questions);
}

int main() {
    surprise_message();
    quiz_user();
    printf("🧠 Thanks for playing! Keep learning! 🧠\n");
    return 0;
}