//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 5
#define MAX_OPTION_LENGTH 50

typedef struct {
    char element[20];
    char symbol[3];
    char question[100];
    char options[4][MAX_OPTION_LENGTH];
    int answer;
} QuizQuestion;

void displayQuestion(QuizQuestion q, int questionNumber) {
    printf("Question %d: %s\n", questionNumber + 1, q.question);
    for(int i = 0; i < 4; i++) {
        printf("  %d. %s\n", i + 1, q.options[i]);
    }
}

int getAnswer() {
    int ans;
    printf("Your answer (1-4): ");
    scanf("%d", &ans);
    return ans - 1; // Adjusting to 0 index
}

void checkAnswer(int userAnswer, int correctAnswer) {
    if(userAnswer == correctAnswer) {
        printf("Correct!\n\n");
    } else {
        printf("Incorrect. The correct answer was option %d.\n\n", correctAnswer + 1);
    }
}

void shuffleQuestions(QuizQuestion *questions, int size) {
    for(int i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        QuizQuestion temp = questions[i];
        questions[i] = questions[j];
        questions[j] = temp;
    }
}

int main() {
    QuizQuestion questions[MAX_QUESTIONS] = {
        {
            "Hydrogen", "H",
            "What is the atomic symbol for Hydrogen?",
            {"H", "He", "H2", "O"}, 
            0
        },
        {
            "Helium", "He",
            "What is the atomic symbol for Helium?",
            {"He", "H2", "H", "Ne"},
            0
        },
        {
            "Lithium", "Li",
            "Which of the following is the symbol for Lithium?",
            {"Li", "L", "Be", "Na"},
            0
        },
        {
            "Beryllium", "Be",
            "Which element has the atomic number 4?",
            {"Li", "Be", "B", "C"},
            1
        },
        {
            "Boron", "B",
            "What is the symbol for Boron?",
            {"B", "Br", "Bl", "Bh"},
            0
        }
    };

    srand(time(NULL));  // Seed random number generator

    shuffleQuestions(questions, MAX_QUESTIONS);

    printf("Welcome to the Periodic Table Quiz!\n\n");

    int score = 0;
    for(int i = 0; i < MAX_QUESTIONS; i++) {
        displayQuestion(questions[i], i);
        int userAnswer = getAnswer();
        checkAnswer(userAnswer, questions[i].answer);
        if(userAnswer == questions[i].answer) {
            score++;
        }
    }

    printf("Your final score is %d out of %d.\n", score, MAX_QUESTIONS);
    printf("Thank you for playing!\n");

    return 0;
}