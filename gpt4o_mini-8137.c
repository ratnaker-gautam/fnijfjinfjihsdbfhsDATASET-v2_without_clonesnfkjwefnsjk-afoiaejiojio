//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 100
#define MAX_OPTION_LENGTH 50
#define MAX_NAME_LENGTH 100

typedef struct {
    char question[256];
    char options[4][MAX_OPTION_LENGTH];
    int answer; // 0 for option A, 1 for B, 2 for C, 3 for D
} Question;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int score;
} Participant;

Question questions[MAX_QUESTIONS];
int totalQuestions = 0;

void addQuestion(const char *q, const char *optA, const char *optB, const char *optC, const char *optD, int ans) {
    strcpy(questions[totalQuestions].question, q);
    strcpy(questions[totalQuestions].options[0], optA);
    strcpy(questions[totalQuestions].options[1], optB);
    strcpy(questions[totalQuestions].options[2], optC);
    strcpy(questions[totalQuestions].options[3], optD);
    questions[totalQuestions].answer = ans;
    totalQuestions++;
}

void displayQuestion(Question q, int qnum) {
    printf("Question %d: %s\n", qnum + 1, q.question);
    printf("A. %s\n", q.options[0]);
    printf("B. %s\n", q.options[1]);
    printf("C. %s\n", q.options[2]);
    printf("D. %s\n", q.options[3]);
}

void takeExam(Participant *p) {
    for (int i = 0; i < totalQuestions; i++) {
        displayQuestion(questions[i], i);
        char choice;
        printf("Your answer (A/B/C/D): ");
        scanf(" %c", &choice);
        
        int answer = -1;
        if (choice == 'A' || choice == 'a') answer = 0;
        else if (choice == 'B' || choice == 'b') answer = 1;
        else if (choice == 'C' || choice == 'c') answer = 2;
        else if (choice == 'D' || choice == 'd') answer = 3;

        if (answer == questions[i].answer) {
            printf("Correct!\n");
            p->score += 1;
        } else {
            printf("Incorrect! Correct answer was %c\n", 'A' + questions[i].answer);
        }
    }
    printf("Exam finished! %s, your score is: %d out of %d\n", p->name, p->score, totalQuestions);
}

int main() {
    // Initializing exam questions
    addQuestion("What is the capital of France?", "Berlin", "Madrid", "Paris", "Lisbon", 2);
    addQuestion("Which planet is known as the Red Planet?", "Earth", "Mars", "Jupiter", "Saturn", 1);
    addQuestion("What is the largest mammal?", "Elephant", "Blue Whale", "Giraffe", "Orca", 1);
    addQuestion("Which element has the chemical symbol 'O'?", "Osmium", "Oxygen", "Gold", "Hydrogen", 1);
    addQuestion("What is the boiling point of water?", "90 degrees", "100 degrees", "110 degrees", "120 degrees", 1);
    
    // Welcome message
    Participant participant;
    printf("Welcome to the Online Examination System\n");
    printf("Please enter your name: ");
    fgets(participant.name, MAX_NAME_LENGTH, stdin);
    participant.name[strcspn(participant.name, "\n")] = 0; // Remove newline character
    participant.score = 0;

    // Taking the exam
    takeExam(&participant);

    return 0;
}