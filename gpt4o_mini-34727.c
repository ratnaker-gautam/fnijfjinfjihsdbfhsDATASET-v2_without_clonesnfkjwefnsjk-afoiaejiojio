//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 5
#define MAX_OPTION 4
#define MAX_LENGTH 100

typedef struct {
    char question[MAX_LENGTH];
    char options[MAX_OPTION][MAX_LENGTH];
    int correctOption;
} Question;

typedef struct {
    char name[50];
    int score;
} Student;

void initializeQuestions(Question questions[]) {
    strcpy(questions[0].question, "What is the capital of France?");
    strcpy(questions[0].options[0], "1) Berlin");
    strcpy(questions[0].options[1], "2) Madrid");
    strcpy(questions[0].options[2], "3) Paris");
    strcpy(questions[0].options[3], "4) Rome");
    questions[0].correctOption = 3;

    strcpy(questions[1].question, "Which planet is known as the Red Planet?");
    strcpy(questions[1].options[0], "1) Earth");
    strcpy(questions[1].options[1], "2) Mars");
    strcpy(questions[1].options[2], "3) Jupiter");
    strcpy(questions[1].options[3], "4) Venus");
    questions[1].correctOption = 2;

    strcpy(questions[2].question, "What is the largest mammal in the world?");
    strcpy(questions[2].options[0], "1) Elephant");
    strcpy(questions[2].options[1], "2) Blue Whale");
    strcpy(questions[2].options[2], "3) Giraffe");
    strcpy(questions[2].options[3], "4) Great White Shark");
    questions[2].correctOption = 2;

    strcpy(questions[3].question, "What is the chemical symbol for gold?");
    strcpy(questions[3].options[0], "1) Pb");
    strcpy(questions[3].options[1], "2) Au");
    strcpy(questions[3].options[2], "3) Ag");
    strcpy(questions[3].options[3], "4) Fe");
    questions[3].correctOption = 2;

    strcpy(questions[4].question, "Who wrote 'Hamlet'?");
    strcpy(questions[4].options[0], "1) Mark Twain");
    strcpy(questions[4].options[1], "2) Charles Dickens");
    strcpy(questions[4].options[2], "3) William Shakespeare");
    strcpy(questions[4].options[3], "4) Jane Austen");
    questions[4].correctOption = 3;
}

void takeExam(Question questions[], Student *student) {
    int answer;
    student->score = 0;

    printf("\n--- Welcome to the Online Examination System ---\n");
    printf("Name: %s\n", student->name);
    printf("Answer the following questions:\n");

    for (int i = 0; i < MAX_QUESTIONS; i++) {
        printf("\nQ%d: %s\n", i + 1, questions[i].question);
        for (int j = 0; j < MAX_OPTION; j++) {
            printf(" %s\n", questions[i].options[j]);
        }

        printf("Your answer (1-%d): ", MAX_OPTION);
        scanf("%d", &answer);

        if (answer == questions[i].correctOption) {
            printf("Correct!\n");
            student->score++;
        } else {
            printf("Wrong! The correct answer is: %d\n", questions[i].correctOption);
        }
    }
}

void showResult(Student student) {
    printf("\n--- Examination Result ---\n");
    printf("Name: %s\n", student.name);
    printf("Total Score: %d out of %d\n", student.score, MAX_QUESTIONS);
    printf("Thank you for participating!\n");
}

int main() {
    Question questions[MAX_QUESTIONS];
    Student student;

    printf("Enter your name: ");
    fgets(student.name, sizeof(student.name), stdin);
    student.name[strcspn(student.name, "\n")] = '\0';  // Remove newline character

    initializeQuestions(questions);
    takeExam(questions, &student);
    showResult(student);

    return 0;
}