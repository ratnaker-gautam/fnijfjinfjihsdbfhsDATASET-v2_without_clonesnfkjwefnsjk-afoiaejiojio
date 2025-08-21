//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 10

typedef struct {
    char question[256];
    char options[4][100];
    char answer;
} Question;

void displayQuestion(Question q, int questionNumber) {
    printf("Question %d: %s\n", questionNumber + 1, q.question);
    for (int i = 0; i < 4; i++) {
        printf("%c. %s\n", 'A' + i, q.options[i]);
    }
}

char getUserAnswer() {
    char answer;
    printf("Your answer (A, B, C, D): ");
    scanf(" %c", &answer);
    return toupper(answer); // Converting to uppercase for consistency
}

void evaluateExam(Question questions[], char userAnswers[], int score) {
    for (int i = 0; i < MAX_QUESTIONS; i++) {
        if (userAnswers[i] == questions[i].answer) {
            score++;
        }
    }
    printf("\nYour total score is: %d out of %d\n", score, MAX_QUESTIONS);
}

void initializeQuestions(Question questions[]) {
    strcpy(questions[0].question, "What is the capital of France?");
    strcpy(questions[0].options[0], "Berlin");
    strcpy(questions[0].options[1], "Madrid");
    strcpy(questions[0].options[2], "Paris");
    strcpy(questions[0].options[3], "Lisbon");
    questions[0].answer = 'C';

    strcpy(questions[1].question, "Which planet is known as the Red Planet?");
    strcpy(questions[1].options[0], "Earth");
    strcpy(questions[1].options[1], "Mars");
    strcpy(questions[1].options[2], "Jupiter");
    strcpy(questions[1].options[3], "Saturn");
    questions[1].answer = 'B';

    strcpy(questions[2].question, "Who wrote 'Romeo and Juliet'?");
    strcpy(questions[2].options[0], "Charles Dickens");
    strcpy(questions[2].options[1], "William Shakespeare");
    strcpy(questions[2].options[2], "Mark Twain");
    strcpy(questions[2].options[3], "Ernest Hemingway");
    questions[2].answer = 'B';

    strcpy(questions[3].question, "What is the largest continent?");
    strcpy(questions[3].options[0], "Africa");
    strcpy(questions[3].options[1], "Asia");
    strcpy(questions[3].options[2], "Europe");
    strcpy(questions[3].options[3], "Australia");
    questions[3].answer = 'B';

    strcpy(questions[4].question, "Which is the smallest ocean?");
    strcpy(questions[4].options[0], "Atlantic Ocean");
    strcpy(questions[4].options[1], "Indian Ocean");
    strcpy(questions[4].options[2], "Arctic Ocean");
    strcpy(questions[4].options[3], "Pacific Ocean");
    questions[4].answer = 'C';

    strcpy(questions[5].question, "What is the boiling point of water?");
    strcpy(questions[5].options[0], "100 degrees Celsius");
    strcpy(questions[5].options[1], "90 degrees Celsius");
    strcpy(questions[5].options[2], "80 degrees Celsius");
    strcpy(questions[5].options[3], "60 degrees Celsius");
    questions[5].answer = 'A';

    strcpy(questions[6].question, "What is the chemical symbol for gold?");
    strcpy(questions[6].options[0], "Au");
    strcpy(questions[6].options[1], "Ag");
    strcpy(questions[6].options[2], "Pb");
    strcpy(questions[6].options[3], "Fe");
    questions[6].answer = 'A';

    strcpy(questions[7].question, "In which year did the Titanic sink?");
    strcpy(questions[7].options[0], "1912");
    strcpy(questions[7].options[1], "1905");
    strcpy(questions[7].options[2], "1898");
    strcpy(questions[7].options[3], "1915");
    questions[7].answer = 'A';

    strcpy(questions[8].question, "What is the hardest natural substance on Earth?");
    strcpy(questions[8].options[0], "Gold");
    strcpy(questions[8].options[1], "Iron");
    strcpy(questions[8].options[2], "Diamond");
    strcpy(questions[8].options[3], "Coal");
    questions[8].answer = 'C';

    strcpy(questions[9].question, "What type of animal is a Komodo dragon?");
    strcpy(questions[9].options[0], "Mammal");
    strcpy(questions[9].options[1], "Bird");
    strcpy(questions[9].options[2], "Reptile");
    strcpy(questions[9].options[3], "Amphibian");
    questions[9].answer = 'C';
}

int main() {
    Question questions[MAX_QUESTIONS];
    char userAnswers[MAX_QUESTIONS];
    int score = 0;

    printf("Welcome to the Online Examination System!\n");
    initializeQuestions(questions);
    
    for (int i = 0; i < MAX_QUESTIONS; i++) {
        displayQuestion(questions[i], i);
        userAnswers[i] = getUserAnswer();
    }

    evaluateExam(questions, userAnswers, score);

    return 0;
}