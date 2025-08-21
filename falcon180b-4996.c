//Falcon-180B DATASET v1.0 Category: Online Examination System ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_QUESTIONS 100
#define MAX_CHOICES 4
#define MAX_STUDENTS 50

// Structure for a question
typedef struct {
    char question[100];
    char choices[MAX_CHOICES][50];
    int answer;
} Question;

// Structure for a student
typedef struct {
    char name[50];
    int score;
} Student;

// Function to initialize a question
void initQuestion(Question* q) {
    printf("Enter the question: ");
    scanf("%s", q->question);
    printf("Enter the number of choices: ");
    scanf("%d", &q->answer);
    for (int i = 0; i < q->answer; i++) {
        printf("Enter choice %d: ", i+1);
        scanf("%s", q->choices[i]);
    }
}

// Function to initialize a student
void initStudent(Student* s) {
    printf("Enter your name: ");
    scanf("%s", s->name);
    s->score = 0;
}

// Function to display a question
void displayQuestion(Question* q) {
    printf("%s\n", q->question);
    for (int i = 0; i < q->answer; i++) {
        printf("%d. %s\n", i+1, q->choices[i]);
    }
}

// Function to check the answer
int checkAnswer(int choice, Question* q) {
    return (choice == q->answer);
}

// Function to evaluate the score
void evaluateScore(Student* s, int correctAnswers) {
    printf("%s, your score is %d out of %d.\n", s->name, correctAnswers, MAX_QUESTIONS);
    s->score += correctAnswers;
}

// Function to generate random numbers
int randInt(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to shuffle an array
void shuffleArray(char arr[], int n) {
    for (int i = 0; i < n; i++) {
        int j = randInt(0, n-1);
        char temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

// Function to run the examination
void runExamination(Question questions[], int n, Student students[], int m) {
    srand(time(NULL));
    int correctAnswers[m];
    memset(correctAnswers, 0, sizeof(correctAnswers));

    for (int i = 0; i < n; i++) {
        int index = randInt(0, n-1);
        Question* q = &questions[index];
        displayQuestion(q);
        for (int j = 0; j < m; j++) {
            int choice = randInt(1, q->answer);
            correctAnswers[j] += checkAnswer(choice, q);
        }
    }

    for (int i = 0; i < m; i++) {
        evaluateScore(&students[i], correctAnswers[i]);
    }
}

// Main function
int main() {
    Question questions[MAX_QUESTIONS];
    initQuestion(questions);

    Student students[MAX_STUDENTS];
    int numStudents;
    printf("Enter the number of students: ");
    scanf("%d", &numStudents);
    for (int i = 0; i < numStudents; i++) {
        initStudent(&students[i]);
    }

    runExamination(questions, MAX_QUESTIONS, students, numStudents);

    return 0;
}