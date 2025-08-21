//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 10
#define MAX_OPTIONS 4

typedef struct {
    char question[256];
    char options[MAX_OPTIONS][256];
    int answer; // index of the correct option
} Question;

typedef struct {
    char name[50];
    Question questions[MAX_QUESTIONS];
    int score;
    int totalQuestions;
} Exam;

void initializeExam(Exam *exam);
void displayQuestion(Question q, int questionNumber);
int getAnswer(int questionNumber);
void evaluateExam(Exam *exam);
void displayResults(Exam *exam);

int main() {
    Exam exam;
    initializeExam(&exam);
    
    printf("Welcome to the Online Examination System\n");
    printf("Please enter your name: ");
    fgets(exam.name, sizeof(exam.name), stdin);
    exam.name[strcspn(exam.name, "\n")] = 0; // remove newline character

    for (int i = 0; i < exam.totalQuestions; i++) {
        displayQuestion(exam.questions[i], i + 1);
        exam.score += getAnswer(i);
    }

    evaluateExam(&exam);
    displayResults(&exam);
    
    return 0;
}

void initializeExam(Exam *exam) {
    strcpy(exam->questions[0].question, "What is the capital of France?");
    strcpy(exam->questions[0].options[0], "Berlin");
    strcpy(exam->questions[0].options[1], "Madrid");
    strcpy(exam->questions[0].options[2], "Paris");
    strcpy(exam->questions[0].options[3], "Rome");
    exam->questions[0].answer = 2; // correct answer is Paris

    strcpy(exam->questions[1].question, "What is 2 + 2?");
    strcpy(exam->questions[1].options[0], "3");
    strcpy(exam->questions[1].options[1], "4");
    strcpy(exam->questions[1].options[2], "5");
    strcpy(exam->questions[1].options[3], "6");
    exam->questions[1].answer = 1; // correct answer is 4

    strcpy(exam->questions[2].question, "Which planet is known as the Red Planet?");
    strcpy(exam->questions[2].options[0], "Earth");
    strcpy(exam->questions[2].options[1], "Mars");
    strcpy(exam->questions[2].options[2], "Jupiter");
    strcpy(exam->questions[2].options[3], "Saturn");
    exam->questions[2].answer = 1; // correct answer is Mars

    strcpy(exam->questions[3].question, "What is the largest ocean on Earth?");
    strcpy(exam->questions[3].options[0], "Atlantic Ocean");
    strcpy(exam->questions[3].options[1], "Indian Ocean");
    strcpy(exam->questions[3].options[2], "Arctic Ocean");
    strcpy(exam->questions[3].options[3], "Pacific Ocean");
    exam->questions[3].answer = 3; // correct answer is Pacific Ocean

    // Add more questions as needed
    exam->totalQuestions = 4; // Update this for the number of initialized questions
    exam->score = 0;
}

void displayQuestion(Question q, int questionNumber) {
    printf("\nQuestion %d: %s\n", questionNumber, q.question);
    for (int i = 0; i < MAX_OPTIONS; i++) {
        printf("%d. %s\n", i + 1, q.options[i]);
    }
}

int getAnswer(int questionNumber) {
    int answer;
    printf("Enter your answer (1-%d): ", MAX_OPTIONS);
    scanf("%d", &answer);
    return (answer - 1); // Convert to zero-based index
}

void evaluateExam(Exam *exam) {
    printf("\nEvaluating your answers...\n");
}

void displayResults(Exam *exam) {
    printf("\nExam Results for %s:\n", exam->name);
    printf("You scored: %d out of %d\n", exam->score, exam->totalQuestions);
    
    if (exam->score == exam->totalQuestions) {
        printf("Amazing! You got all answers correct!\n");
    } else if (exam->score >= exam->totalQuestions / 2) {
        printf("Good Job! You passed the exam.\n");
    } else {
        printf("Better luck next time. Keep practicing!\n");
    }
}