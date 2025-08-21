//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 5
#define MAX_ANSWER_LENGTH 100

typedef struct {
    char question[256];
    char options[4][256];
    int correct_option;
} QuizQuestion;

void initializeQuestions(QuizQuestion questions[]) {
    strcpy(questions[0].question, "What is the capital of France?");
    strcpy(questions[0].options[0], "1. Berlin");
    strcpy(questions[0].options[1], "2. Madrid");
    strcpy(questions[0].options[2], "3. Paris");
    strcpy(questions[0].options[3], "4. Rome");
    questions[0].correct_option = 2;

    strcpy(questions[1].question, "Which planet is known as the Red Planet?");
    strcpy(questions[1].options[0], "1. Earth");
    strcpy(questions[1].options[1], "2. Mars");
    strcpy(questions[1].options[2], "3. Venus");
    strcpy(questions[1].options[3], "4. Jupiter");
    questions[1].correct_option = 1;

    strcpy(questions[2].question, "Who wrote 'Hamlet'?");
    strcpy(questions[2].options[0], "1. Charles Dickens");
    strcpy(questions[2].options[1], "2. Mark Twain");
    strcpy(questions[2].options[2], "3. William Shakespeare");
    strcpy(questions[2].options[3], "4. Leo Tolstoy");
    questions[2].correct_option = 2;

    strcpy(questions[3].question, "What is the boiling point of water?");
    strcpy(questions[3].options[0], "1. 90 degrees Celsius");
    strcpy(questions[3].options[1], "2. 100 degrees Celsius");
    strcpy(questions[3].options[2], "3. 80 degrees Celsius");
    strcpy(questions[3].options[3], "4. 120 degrees Celsius");
    questions[3].correct_option = 1;

    strcpy(questions[4].question, "In which year did the Titanic sink?");
    strcpy(questions[4].options[0], "1. 1905");
    strcpy(questions[4].options[1], "2. 1912");
    strcpy(questions[4].options[2], "3. 1915");
    strcpy(questions[4].options[3], "4. 1920");
    questions[4].correct_option = 1;
}

void displayQuestion(QuizQuestion question, int question_number) {
    printf("Question %d: %s\n", question_number + 1, question.question);
    for (int i = 0; i < 4; ++i) {
        printf("%s\n", question.options[i]);
    }
}

int getUserAnswer() {
    int answer;
    printf("Your answer (1-4): ");
    scanf("%d", &answer);
    return answer - 1;  // Convert to 0-indexed
}

void displayScore(int score) {
    printf("Your score: %d out of %d\n", score, MAX_QUESTIONS);
}

void playQuiz() {
    QuizQuestion questions[MAX_QUESTIONS];
    int score = 0;

    initializeQuestions(questions);

    for (int i = 0; i < MAX_QUESTIONS; ++i) {
        displayQuestion(questions[i], i);
        int answer = getUserAnswer();
        if (answer == questions[i].correct_option) {
            printf("Correct!\n\n");
            score++;
        } else {
            printf("Wrong! The correct answer was: %s\n\n", questions[i].options[questions[i].correct_option]);
        }
    }

    displayScore(score);
}

int main() {
    printf("Welcome to the Quiz!\n");
    printf("=====================\n");

    playQuiz();

    printf("Thank you for playing!\n");
    return 0;
}