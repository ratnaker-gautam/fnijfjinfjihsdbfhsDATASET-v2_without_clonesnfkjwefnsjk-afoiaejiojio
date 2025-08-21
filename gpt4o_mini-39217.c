//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_QUESTIONS 10
#define MAX_OPTION 4

typedef struct {
    char question[256];
    char options[MAX_OPTION][100];
    int correct_option;
} QuizQuestion;

void initializeQuestions(QuizQuestion questions[], int num_questions) {
    // Sample questions
    strcpy(questions[0].question, "What is the symbol for Gold?");
    strcpy(questions[0].options[0], "Au");
    strcpy(questions[0].options[1], "Ag");
    strcpy(questions[0].options[2], "Pb");
    strcpy(questions[0].options[3], "Fe");
    questions[0].correct_option = 0; // First option is correct

    strcpy(questions[1].question, "Which element has the atomic number 6?");
    strcpy(questions[1].options[0], "Oxygen");
    strcpy(questions[1].options[1], "Nitrogen");
    strcpy(questions[1].options[2], "Carbon");
    strcpy(questions[1].options[3], "Boron");
    questions[1].correct_option = 2;

    strcpy(questions[2].question, "What is the chemical symbol for Water?");
    strcpy(questions[2].options[0], "O2");
    strcpy(questions[2].options[1], "H2O");
    strcpy(questions[2].options[2], "H2");
    strcpy(questions[2].options[3], "HO2");
    questions[2].correct_option = 1;

    strcpy(questions[3].question, "Which element is known for its heavy metal properties despite being light?");
    strcpy(questions[3].options[0], "Aluminium");
    strcpy(questions[3].options[1], "Hassium");
    strcpy(questions[3].options[2], "Lithium");
    strcpy(questions[3].options[3], "Sodium");
    questions[3].correct_option = 0;

    strcpy(questions[4].question, "What is the most abundant gas in the Earth's atmosphere?");
    strcpy(questions[4].options[0], "Oxygen");
    strcpy(questions[4].options[1], "Nitrogen");
    strcpy(questions[4].options[2], "Carbon Dioxide");
    strcpy(questions[4].options[3], "Argon");
    questions[4].correct_option = 1;

    // Add more questions as needed
}

void shuffleQuestions(QuizQuestion questions[], int num_questions) {
    srand(time(0));
    for (int i = num_questions - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        QuizQuestion temp = questions[i];
        questions[i] = questions[j];
        questions[j] = temp;
    }
}

void thankYou() {
    printf("Thank you for participating in this periodic table quiz!\n");
    printf("Your enthusiasm for learning chemistry is inspiring! Let's get started.\n\n");
}

void displayQuestion(QuizQuestion question) {
    printf("%s\n", question.question);
    for (int i = 0; i < MAX_OPTION; i++) {
        printf("%d. %s\n", i + 1, question.options[i]);
    }
}

int main() {
    QuizQuestion questions[MAX_QUESTIONS];
    int user_answer;
    int score = 0;

    thankYou();
    initializeQuestions(questions, MAX_QUESTIONS);
    shuffleQuestions(questions, MAX_QUESTIONS);

    for (int i = 0; i < MAX_QUESTIONS; i++) {
        displayQuestion(questions[i]);
        printf("Your answer (1-%d): ", MAX_OPTION);
        scanf("%d", &user_answer);
        
        if (user_answer - 1 == questions[i].correct_option) {
            printf("Correct! Well done.\n\n");
            score++;
        } else {
            printf("Oops! The correct answer is: %s\n\n", questions[i].options[questions[i].correct_option]);
        }
    }

    printf("Quiz completed! You scored %d out of %d.\n", score, MAX_QUESTIONS);
    printf("Thank you for your time and effort! Keep exploring the wonders of chemistry!\n");
    return 0;
}