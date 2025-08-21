//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 50
#define MAX_OPTIONS 4
#define MAX_NAME_LENGTH 100

typedef struct {
    char question[256];
    char options[MAX_OPTIONS][256];
    int correctAnswer; // Index of the correct answer (0 to MAX_OPTIONS-1)
} Question;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int score;
} Participant;

int loadQuestions(Question questions[]) {
    // Load questions into the questions array
    int numQuestions = 0;

    // Example questions
    strcpy(questions[numQuestions].question, "What is the capital of France?");
    strcpy(questions[numQuestions].options[0], "Berlin");
    strcpy(questions[numQuestions].options[1], "Madrid");
    strcpy(questions[numQuestions].options[2], "Paris");
    strcpy(questions[numQuestions].options[3], "Rome");
    questions[numQuestions].correctAnswer = 2;
    numQuestions++;

    strcpy(questions[numQuestions].question, "Which planet is known as the Red Planet?");
    strcpy(questions[numQuestions].options[0], "Earth");
    strcpy(questions[numQuestions].options[1], "Mars");
    strcpy(questions[numQuestions].options[2], "Jupiter");
    strcpy(questions[numQuestions].options[3], "Saturn");
    questions[numQuestions].correctAnswer = 1;
    numQuestions++;

    // Add more questions as needed.

    return numQuestions;
}

void takeExam(Question questions[], int numQuestions, Participant *participant) {
    printf("Welcome, %s! Let's start the exam.\n", participant->name);
    participant->score = 0;

    for (int i = 0; i < numQuestions; i++) {
        printf("\nQuestion %d: %s\n", i + 1, questions[i].question);
        for (int j = 0; j < MAX_OPTIONS; j++) {
            printf("%d. %s\n", j + 1, questions[i].options[j]);
        }

        int answer;
        printf("Your answer (1-%d): ", MAX_OPTIONS);
        scanf("%d", &answer);

        if (answer - 1 == questions[i].correctAnswer) {
            printf("Correct!\n");
            participant->score++;
        } else {
            printf("Incorrect! The correct answer is: %s\n", questions[i].options[questions[i].correctAnswer]);
        }
    }

    printf("\nExam finished! You scored %d out of %d.\n", participant->score, numQuestions);
}

int main() {
    Question questions[MAX_QUESTIONS];
    int numQuestions = loadQuestions(questions);

    Participant participant;
    printf("Enter your name: ");
    fgets(participant.name, sizeof(participant.name), stdin);
    participant.name[strcspn(participant.name, "\n")] = 0; // Remove newline

    takeExam(questions, numQuestions, &participant);

    return 0;
}