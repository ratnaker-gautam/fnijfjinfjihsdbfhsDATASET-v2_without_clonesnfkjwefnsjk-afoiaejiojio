//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 100
#define MAX_QUESTIONS 10
#define MAX_LEN 100

typedef struct {
    char question[MAX_LEN];
    char options[4][MAX_LEN];
    char answer;
} Question;

typedef struct {
    int id;
    char name[MAX_LEN];
    int score;
} Student;

void displayQuestion(Question q) {
    printf("%s\n", q.question);
    for (int i = 0; i < 4; i++) {
        printf("   %c. %s\n", 'A' + i, q.options[i]);
    }
}

void takeExamination(Student student, Question questions[], int questionCount) {
    printf("\n-- Welcome %s to the Online Examination --\n", student.name);
    student.score = 0;

    for (int i = 0; i < questionCount; i++) {
        displayQuestion(questions[i]);
        char answer;
        printf("\nYour answer (A/B/C/D): ");
        scanf(" %c", &answer);
        
        if (toupper(answer) == questions[i].answer) {
            printf("Correct!\n");
            student.score++;
        } else {
            printf("Wrong! The correct answer was %c.\n", questions[i].answer);
        }
    }
    
    printf("\n-- Examination Completed! --\n");
    printf("Student ID: %d\n", student.id);
    printf("Score: %d out of %d\n", student.score, questionCount);
}

void initializeQuestions(Question questions[], int *count) {
    *count = 0;

    strcpy(questions[(*count)++].question, "What is the capital of France?");
    strcpy(questions[0].options[0], "Berlin");
    strcpy(questions[0].options[1], "Madrid");
    strcpy(questions[0].options[2], "Paris");
    strcpy(questions[0].options[3], "Lisbon");
    questions[0].answer = 'C';

    strcpy(questions[(*count)++].question, "What is 2 + 2?");
    strcpy(questions[1].options[0], "3");
    strcpy(questions[1].options[1], "4");
    strcpy(questions[1].options[2], "5");
    strcpy(questions[1].options[3], "6");
    questions[1].answer = 'B';

    strcpy(questions[(*count)++].question, "Which planet is known as the Red Planet?");
    strcpy(questions[2].options[0], "Earth");
    strcpy(questions[2].options[1], "Mars");
    strcpy(questions[2].options[2], "Jupiter");
    strcpy(questions[2].options[3], "Saturn");
    questions[2].answer = 'B';

    strcpy(questions[(*count)++].question, "Who wrote 'Romeo and Juliet'?");
    strcpy(questions[3].options[0], "Charles Dickens");
    strcpy(questions[3].options[1], "Mark Twain");
    strcpy(questions[3].options[2], "William Shakespeare");
    strcpy(questions[3].options[3], "Jane Austen");
    questions[3].answer = 'C';

    strcpy(questions[(*count)++].question, "What is the largest ocean on Earth?");
    strcpy(questions[4].options[0], "Atlantic Ocean");
    strcpy(questions[4].options[1], "Indian Ocean");
    strcpy(questions[4].options[2], "Southern Ocean");
    strcpy(questions[4].options[3], "Pacific Ocean");
    questions[4].answer = 'D';

    // Additional questions can be added similarly...
}

int main() {
    Student students[MAX_STUDENTS];
    Question questions[MAX_QUESTIONS];
    int questionCount = 0;

    initializeQuestions(questions, &questionCount);

    // Sample Student Information
    students[0].id = 1;
    strcpy(students[0].name, "Alice");

    takeExamination(students[0], questions, questionCount);

    return 0;
}