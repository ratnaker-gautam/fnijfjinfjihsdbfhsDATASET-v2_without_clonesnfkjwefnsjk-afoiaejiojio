//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 100
#define MAX_OPTION 4
#define MAX_NAME 50

typedef struct {
    char question[256];
    char options[MAX_OPTION][100];
    int answer; // index of correct option
} Question;

typedef struct {
    char name[MAX_NAME];
    int score;
    int totalQuestions;
} User;

void displayWelcome() {
    printf("\n-----------------------------------\n");
    printf("       Online Examination System    \n");
    printf("-----------------------------------\n");
}

void addQuestion(Question *q, const char *question, char options[MAX_OPTION][100], int answer) {
    strcpy(q->question, question);
    for (int i = 0; i < MAX_OPTION; i++) {
        strcpy(q->options[i], options[i]);
    }
    q->answer = answer;
}

void takeExam(User *user, Question *questions, int totalQuestions) {
    int score = 0;
    for (int i = 0; i < totalQuestions; i++) {
        printf("\nQuestion %d: %s\n", i + 1, questions[i].question);
        for (int j = 0; j < MAX_OPTION; j++) {
            printf("%d: %s\n", j + 1, questions[i].options[j]);
        }
        int response;
        printf("Your answer (1-%d): ", MAX_OPTION);
        scanf("%d", &response);
        if (response - 1 == questions[i].answer) {
            printf("Correct!\n");
            score++;
        } else {
            printf("Wrong! The correct answer was %d.\n", questions[i].answer + 1);
        }
    }
    user->score = score;
    user->totalQuestions = totalQuestions;
}

void displayResult(User *user) {
    printf("\n----------- Examinatoin Result -----------\n");
    printf("Name: %s\n", user->name);
    printf("Score: %d out of %d\n", user->score, user->totalQuestions);
    printf("------------------------------------------\n");
}

int main() {
    displayWelcome();
    
    User user;
    printf("Enter your name: ");
    fgets(user.name, MAX_NAME, stdin);
    user.name[strcspn(user.name, "\n")] = 0; // Removes trailing newline

    Question questions[MAX_QUESTIONS];
    int totalQuestions = 0;

    // Define some example questions
    char options1[MAX_OPTION][100] = {"2", "3", "4", "5"};
    addQuestion(&questions[totalQuestions++], "What is 1 + 1?", options1, 0);

    char options2[MAX_OPTION][100] = {"Earth", "Moon", "Sun", "Mars"};
    addQuestion(&questions[totalQuestions++], "Which planet is known as the Red Planet?", options2, 3);

    char options3[MAX_OPTION][100] = {"H2O", "CO2", "O2", "N2"};
    addQuestion(&questions[totalQuestions++], "What is the chemical formula for water?", options3, 0);

    char options4[MAX_OPTION][100] = {"Einstein", "Newton", "Galileo", "Curie"};
    addQuestion(&questions[totalQuestions++], "Who formulated the theory of relativity?", options4, 0);

    // Taking the exam
    takeExam(&user, questions, totalQuestions);
    
    // Displaying results
    displayResult(&user);

    return 0;
}