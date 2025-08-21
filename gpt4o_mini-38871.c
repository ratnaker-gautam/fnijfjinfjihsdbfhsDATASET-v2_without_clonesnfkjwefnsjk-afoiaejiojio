//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 100
#define MAX_OPTION 4
#define NAME_SIZE 50

typedef struct {
    char question[256];
    char options[MAX_OPTION][100];
    int answer; // 0-based index of correct option
} Question;

typedef struct {
    char name[NAME_SIZE];
    int score;
    int totalQuestions;
} Student;

void addQuestion(Question *q, const char *question, const char options[MAX_OPTION][100], int answer) {
    strcpy(q->question, question);
    for (int i = 0; i < MAX_OPTION; i++) {
        strcpy(q->options[i], options[i]);
    }
    q->answer = answer;
}

void displayQuestion(Question *q, int qNum) {
    printf("Question %d: %s\n", qNum + 1, q->question);
    for (int i = 0; i < MAX_OPTION; i++) {
        printf("%d. %s\n", i + 1, q->options[i]);
    }
}

int getStudentAnswer() {
    int answer;
    printf("Your answer (1-%d): ", MAX_OPTION);
    scanf("%d", &answer);
    return answer - 1; // Convert to 0-based index
}

void takeExam(Question *questions, int totalQuestions, Student *student) {
    printf("Starting the exam for student: %s\n", student->name);
    student->score = 0;

    for (int i = 0; i < totalQuestions; i++) {
        displayQuestion(&questions[i], i);
        int studentAnswer = getStudentAnswer();
        
        if (studentAnswer == questions[i].answer) {
            printf("Correct!\n\n");
            student->score++;
        } else {
            printf("Wrong! The correct answer was option %d.\n\n", questions[i].answer + 1);
        }
    }
    student->totalQuestions = totalQuestions;
    printf("Exam finished! Your score: %d out of %d\n", student->score, student->totalQuestions);
}

void storeResults(Student *student) {
    FILE *file = fopen("results.txt", "a");
    if (file != NULL) {
        fprintf(file, "Name: %s, Score: %d, Total Questions: %d\n", student->name, student->score, student->totalQuestions);
        fclose(file);
        printf("Results have been saved to results.txt\n");
    } else {
        printf("Error saving results!\n");
    }
}

int main() {
    Question questions[MAX_QUESTIONS];
    Student student;
    int totalQuestions = 0;

    // Define some example questions
    addQuestion(&questions[totalQuestions++], "What is the capital of France?", (char[][100]){"Berlin", "Madrid", "Paris", "Rome"}, 2);
    addQuestion(&questions[totalQuestions++], "Which language is primarily spoken in Brazil?", (char[][100]){"Spanish", "French", "Portuguese", "English"}, 2);
    addQuestion(&questions[totalQuestions++], "What is the smallest prime number?", (char[][100]){"1", "2", "3", "5"}, 1);
    addQuestion(&questions[totalQuestions++], "Who wrote 'Hamlet'?", (char[][100]){"Charles Dickens", "Leo Tolstoy", "William Shakespeare", "Mark Twain"}, 2);
    addQuestion(&questions[totalQuestions++], "What is the boiling point of water?", (char[][100]){"0°C", "50°C", "100°C", "200°C"}, 2);

    printf("Enter your name: ");
    scanf("%s", student.name);

    takeExam(questions, totalQuestions, &student);
    storeResults(&student);

    return 0;
}