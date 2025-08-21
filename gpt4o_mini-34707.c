//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 50
#define MAX_OPTIONS 4
#define MAX_LENGTH 100

typedef struct {
    char question[MAX_LENGTH];
    char options[MAX_OPTIONS][MAX_LENGTH];
    int answer;
} Question;

typedef struct {
    char name[MAX_LENGTH];
    Question questions[MAX_QUESTIONS];
    int total_questions;
} Exam;

void initialize_exam(Exam *exam);
void add_question(Exam *exam, const char *question, const char *options[], int answer);
void conduct_exam(Exam *exam);
void display_results(Exam *exam, int score);

int main() {
    Exam myExam;
    initialize_exam(&myExam);
    
    // Sample questions
    const char *options1[] = {"Option A", "Option B", "Option C", "Option D"};
    add_question(&myExam, "What is 2 + 2?", options1, 0); // Correct answer is Option A (0 index)

    const char *options2[] = {"Earth", "Mars", "Venus", "Pluto"};
    add_question(&myExam, "Which planet is known as the Red Planet?", options2, 1); // Mars

    const char *options3[] = {"H2O", "CO2", "NaCl", "O2"};
    add_question(&myExam, "What is the chemical formula of water?", options3, 0); // H2O

    printf("Enter your name: ");
    fgets(myExam.name, MAX_LENGTH, stdin);
    myExam.name[strcspn(myExam.name, "\n")] = 0; // Remove newline character

    conduct_exam(&myExam);
    return 0;
}

void initialize_exam(Exam *exam) {
    strcpy(exam->name, "Unknown");
    exam->total_questions = 0;
}

void add_question(Exam *exam, const char *question, const char *options[], int answer) {
    if (exam->total_questions < MAX_QUESTIONS) {
        strcpy(exam->questions[exam->total_questions].question, question);
        for (int i = 0; i < MAX_OPTIONS; i++) {
            strcpy(exam->questions[exam->total_questions].options[i], options[i]);
        }
        exam->questions[exam->total_questions].answer = answer;
        exam->total_questions++;
    } else {
        printf("Maximum number of questions reached!\n");
    }
}

void conduct_exam(Exam *exam) {
    int score = 0;
    int user_answer;
    
    printf("\nWelcome to the exam, %s! You have %d questions to answer.\n\n", exam->name, exam->total_questions);
    
    for (int i = 0; i < exam->total_questions; i++) {
        printf("Question %d: %s\n", i + 1, exam->questions[i].question);
        for (int j = 0; j < MAX_OPTIONS; j++) {
            printf("%d) %s\n", j + 1, exam->questions[i].options[j]);
        }
        printf("Your answer (1-%d): ", MAX_OPTIONS);
        scanf("%d", &user_answer);
        
        if (user_answer - 1 == exam->questions[i].answer) {
            printf("Correct!\n");
            score++;
        } else {
            printf("Wrong! The correct answer was %s.\n", exam->questions[i].options[exam->questions[i].answer]);
        }
        printf("\n");
    }
    
    display_results(exam, score);
}

void display_results(Exam *exam, int score) {
    printf("Exam completed, %s! You answered %d out of %d correctly.\n",
           exam->name, score, exam->total_questions);
}