//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 5
#define MAX_STUDENTS 100

typedef struct {
    char question[256];
    char options[4][50];
    int answer; // index of the correct option
} Question;

typedef struct {
    char name[50];
    int score;
} Student;

void displayInstructions() {
    printf("Welcome to the Online Examination System!\n");
    printf("Instructions:\n");
    printf("1. You will be asked a total of %d questions.\n", MAX_QUESTIONS);
    printf("2. Each question has 4 options; choose one option per question.\n");
    printf("3. After the exam, your score will be calculated and displayed.\n");
}

void takeExam(Question questions[], Student* student) {
    int response;
    printf("\nStarting the exam for %s!\n", student->name);
    student->score = 0;

    for (int i = 0; i < MAX_QUESTIONS; i++) {
        printf("\nQuestion %d: %s\n", i + 1, questions[i].question);
        for (int j = 0; j < 4; j++) {
            printf("\t%d. %s\n", j + 1, questions[i].options[j]);
        }

        printf("Select your answer (1-4): ");
        scanf("%d", &response);
        response--; // to match with zero-based index
        
        if (response == questions[i].answer) {
            printf("Correct!\n");
            student->score++;
        } else {
            printf("Incorrect. The correct answer was: %d. %s\n", questions[i].answer + 1, questions[i].options[questions[i].answer]);
        }
    }
}

void displayResult(Student* student) {
    printf("\nExam finished! Your score is: %d out of %d\n", student->score, MAX_QUESTIONS);
}

void initializeQuestions(Question questions[]) {
    strcpy(questions[0].question, "What is the capital of France?");
    strcpy(questions[0].options[0], "Berlin");
    strcpy(questions[0].options[1], "Madrid");
    strcpy(questions[0].options[2], "Paris");
    strcpy(questions[0].options[3], "Rome");
    questions[0].answer = 2; // Paris

    strcpy(questions[1].question, "Which planet is known as the Red Planet?");
    strcpy(questions[1].options[0], "Earth");
    strcpy(questions[1].options[1], "Mars");
    strcpy(questions[1].options[2], "Jupiter");
    strcpy(questions[1].options[3], "Venus");
    questions[1].answer = 1; // Mars

    strcpy(questions[2].question, "What is 2 + 2?");
    strcpy(questions[2].options[0], "3");
    strcpy(questions[2].options[1], "4");
    strcpy(questions[2].options[2], "5");
    strcpy(questions[2].options[3], "6");
    questions[2].answer = 1; // 4

    strcpy(questions[3].question, "Who wrote 'Hamlet'?");
    strcpy(questions[3].options[0], "Charles Dickens");
    strcpy(questions[3].options[1], "Mark Twain");
    strcpy(questions[3].options[2], "William Shakespeare");
    strcpy(questions[3].options[3], "J.K. Rowling");
    questions[3].answer = 2; // Shakespeare

    strcpy(questions[4].question, "What is the largest ocean on Earth?");
    strcpy(questions[4].options[0], "Atlantic Ocean");
    strcpy(questions[4].options[1], "Indian Ocean");
    strcpy(questions[4].options[2], "Arctic Ocean");
    strcpy(questions[4].options[3], "Pacific Ocean");
    questions[4].answer = 3; // Pacific
}

int main() {
    Student students[MAX_STUDENTS];
    Question questions[MAX_QUESTIONS];

    initializeQuestions(questions);
    displayInstructions();

    printf("Please enter your name: ");
    fgets(students[0].name, sizeof(students[0].name), stdin);
    students[0].name[strcspn(students[0].name, "\n")] = '\0'; // remove newline character

    takeExam(questions, &students[0]);
    displayResult(&students[0]);

    return 0;
}