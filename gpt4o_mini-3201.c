//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 10
#define MAX_OPTION 4
#define MAX_NAME_LEN 50

typedef struct {
    char question[255];
    char options[MAX_OPTION][100];
    int answer;
} Question;

typedef struct {
    char name[MAX_NAME_LEN];
    int score;
} Student;

void initializeQuestions(Question questions[]) {
    strcpy(questions[0].question, "What is the capital of France?");
    strcpy(questions[0].options[0], "1. Paris");
    strcpy(questions[0].options[1], "2. London");
    strcpy(questions[0].options[2], "3. Berlin");
    strcpy(questions[0].options[3], "4. Madrid");
    questions[0].answer = 0;
    
    strcpy(questions[1].question, "What is 2 + 2?");
    strcpy(questions[1].options[0], "1. 3");
    strcpy(questions[1].options[1], "2. 4");
    strcpy(questions[1].options[2], "3. 5");
    strcpy(questions[1].options[3], "4. 6");
    questions[1].answer = 1;

    strcpy(questions[2].question, "Who wrote 'Hamlet'?");
    strcpy(questions[2].options[0], "1. Charles Dickens");
    strcpy(questions[2].options[1], "2. William Shakespeare");
    strcpy(questions[2].options[2], "3. Mark Twain");
    strcpy(questions[2].options[3], "4. J.K. Rowling");
    questions[2].answer = 1;

    // Add more questions as needed...
    for (int i = 3; i < MAX_QUESTIONS; i++) {
        sprintf(questions[i].question, "Sample question %d?", i + 1);
        for (int j = 0; j < MAX_OPTION; j++) {
            sprintf(questions[i].options[j], "%d. Option %d", j + 1, j + 1);
        }
        questions[i].answer = 0; // Default answer index
    }
}

void displayQuestion(const Question *q, int questionNumber) {
    printf("Question %d: %s\n", questionNumber + 1, q->question);
    for (int i = 0; i < MAX_OPTION; i++) {
        printf("%s\n", q->options[i]);
    }
}

int getStudentAnswer() {
    int answer;
    printf("Enter the correct option (1-%d): ", MAX_OPTION);
    scanf("%d", &answer);
    return answer - 1; // Convert to 0-based index
}

void takeExam(Student *student, Question questions[]) {
    student->score = 0;
    printf("Welcome to the Online Examination, %s!\n", student->name);
    
    for (int i = 0; i < MAX_QUESTIONS; i++) {
        displayQuestion(&questions[i], i);
        int studentAnswer = getStudentAnswer();
        
        if (studentAnswer == questions[i].answer) {
            printf("Correct!\n");
            student->score++;
        } else {
            printf("Wrong! The correct answer was: %d. %s\n", 
                questions[i].answer + 1, questions[i].options[questions[i].answer]);
        }
        printf("\n");
    }
    
    printf("Exam completed! Your score: %d out of %d\n", student->score, MAX_QUESTIONS);
}

void takeStudentInfo(Student *student) {
    printf("Enter your name: ");
    scanf("%s", student->name);
}

int main() {
    Student student;
    Question questions[MAX_QUESTIONS];
    
    initializeQuestions(questions);
    takeStudentInfo(&student);
    takeExam(&student, questions);
    
    return 0;
}