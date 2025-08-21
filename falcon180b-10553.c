//Falcon-180B DATASET v1.0 Category: Online Examination System ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_QUESTIONS 100
#define MAX_OPTIONS 4
#define MAX_STUDENTS 100

typedef struct {
    char question[100];
    char option1[50];
    char option2[50];
    char option3[50];
    char option4[50];
    char answer[2];
} Question;

typedef struct {
    int rollNo;
    int score;
} Student;

void generateQuestion(Question *q) {
    srand(time(NULL));
    int randomIndex = rand() % 4;
    strcpy(q->answer, (char)('A' + randomIndex));
    for(int i=0; i<randomIndex; i++) {
        strcpy(q->option1, q->option2);
        strcpy(q->option2, q->option3);
        strcpy(q->option3, q->option4);
    }
    strcpy(q->option4, q->option1);
}

int main() {
    int numQuestions;
    printf("Enter the number of questions: ");
    scanf("%d", &numQuestions);

    Question questions[numQuestions];

    for(int i=0; i<numQuestions; i++) {
        printf("Enter question %d: ", i+1);
        scanf("%s", questions[i].question);
        printf("Enter option 1: ");
        scanf("%s", questions[i].option1);
        printf("Enter option 2: ");
        scanf("%s", questions[i].option2);
        printf("Enter option 3: ");
        scanf("%s", questions[i].option3);
        printf("Enter option 4: ");
        scanf("%s", questions[i].option4);
        generateQuestion(&questions[i]);
    }

    int numStudents;
    printf("Enter the number of students: ");
    scanf("%d", &numStudents);

    Student students[numStudents];

    for(int i=0; i<numStudents; i++) {
        printf("Enter student %d's roll number: ", i+1);
        scanf("%d", &students[i].rollNo);
    }

    int maxScore = 0;

    for(int i=0; i<numStudents; i++) {
        int score = 0;
        for(int j=0; j<numQuestions; j++) {
            printf("Student %d's answer for question %d: ", students[i].rollNo, j+1);
            char answer;
            scanf(" %c", &answer);
            if(answer == questions[j].answer[0]) {
                score++;
            }
        }
        if(score > maxScore) {
            maxScore = score;
        }
        students[i].score = score;
    }

    printf("Maximum score: %d\n", maxScore);

    return 0;
}