//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 5
#define MAX_OPTION 4

typedef struct {
    char question[256];
    char options[MAX_OPTION][256];
    char answer;
} Question;

typedef struct {
    Question questions[MAX_QUESTIONS];
    int totalScore;
} Exam;

void initializeExam(Exam *exam) {
    strcpy(exam->questions[0].question, "What is the capital of France?");
    strcpy(exam->questions[0].options[0], "A) Berlin");
    strcpy(exam->questions[0].options[1], "B) Madrid");
    strcpy(exam->questions[0].options[2], "C) Paris");
    strcpy(exam->questions[0].options[3], "D) Lisbon");
    exam->questions[0].answer = 'C';

    strcpy(exam->questions[1].question, "Which language is primarily used for web development?");
    strcpy(exam->questions[1].options[0], "A) C++");
    strcpy(exam->questions[1].options[1], "B) Python");
    strcpy(exam->questions[1].options[2], "C) HTML");
    strcpy(exam->questions[1].options[3], "D) Java");
    exam->questions[1].answer = 'C';

    strcpy(exam->questions[2].question, "What year did the Titanic sink?");
    strcpy(exam->questions[2].options[0], "A) 1910");
    strcpy(exam->questions[2].options[1], "B) 1912");
    strcpy(exam->questions[2].options[2], "C) 1914");
    strcpy(exam->questions[2].options[3], "D) 1916");
    exam->questions[2].answer = 'B';

    strcpy(exam->questions[3].question, "How many continents are there on Earth?");
    strcpy(exam->questions[3].options[0], "A) 5");
    strcpy(exam->questions[3].options[1], "B) 6");
    strcpy(exam->questions[3].options[2], "C) 7");
    strcpy(exam->questions[3].options[3], "D) 8");
    exam->questions[3].answer = 'C';

    strcpy(exam->questions[4].question, "Which planet is known as the Red Planet?");
    strcpy(exam->questions[4].options[0], "A) Earth");
    strcpy(exam->questions[4].options[1], "B) Mars");
    strcpy(exam->questions[4].options[2], "C) Jupiter");
    strcpy(exam->questions[4].options[3], "D) Venus");
    exam->questions[4].answer = 'B';

    exam->totalScore = 0;
}

void conductExam(Exam *exam) {
    char userAnswer;
    for (int i = 0; i < MAX_QUESTIONS; i++) {
        printf("Question %d: %s\n", i + 1, exam->questions[i].question);
        for (int j = 0; j < MAX_OPTION; j++) {
            printf("%s\n", exam->questions[i].options[j]);
        }
        printf("Your answer: ");
        scanf(" %c", &userAnswer);
        userAnswer = toupper(userAnswer); // Convert to uppercase for consistency

        if (userAnswer == exam->questions[i].answer) {
            printf("Correct!\n");
            exam->totalScore++;
        } else {
            printf("Wrong! The correct answer was %c.\n", exam->questions[i].answer);
        }
        printf("\n");
    }
}

void displayResults(Exam *exam) {
    printf("You scored %d out of %d.\n", exam->totalScore, MAX_QUESTIONS);
    if (exam->totalScore == MAX_QUESTIONS) {
        printf("Excellent work! You're a genius!\n");
    } else if (exam->totalScore >= (MAX_QUESTIONS / 2)) {
        printf("Good job! You have a solid understanding!\n");
    } else {
        printf("Keep trying! Practice makes perfect.\n");
    }
}

int main() {
    Exam exam;
    initializeExam(&exam);
    conductExam(&exam);
    displayResults(&exam);
    return 0;
}