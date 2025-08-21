//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_QUESTIONS 10
#define MAX_OPTIONS 4
#define MAX_LENGTH 100

typedef struct {
    char question[MAX_LENGTH];
    char options[MAX_OPTIONS][MAX_LENGTH];
    int answer_index;
} Question;

void generate_questions(Question questions[]) {
    strcpy(questions[0].question, "What is the capital of France?");
    strcpy(questions[0].options[0], "Paris");
    strcpy(questions[0].options[1], "Madrid");
    strcpy(questions[0].options[2], "Rome");
    strcpy(questions[0].options[3], "Berlin");
    questions[0].answer_index = 0;

    strcpy(questions[1].question, "Which planet is known as the Red Planet?");
    strcpy(questions[1].options[0], "Earth");
    strcpy(questions[1].options[1], "Mars");
    strcpy(questions[1].options[2], "Jupiter");
    strcpy(questions[1].options[3], "Saturn");
    questions[1].answer_index = 1;

    // Add more questions here...
    strcpy(questions[2].question, "Which element has the chemical symbol 'O'?");
    strcpy(questions[2].options[0], "Oxygen");
    strcpy(questions[2].options[1], "Gold");
    strcpy(questions[2].options[2], "Silver");
    strcpy(questions[2].options[3], "Hydrogen");
    questions[2].answer_index = 0;

    strcpy(questions[3].question, "How many continents are there?");
    strcpy(questions[3].options[0], "5");
    strcpy(questions[3].options[1], "6");
    strcpy(questions[3].options[2], "7");
    strcpy(questions[3].options[3], "8");
    questions[3].answer_index = 2;

    strcpy(questions[4].question, "What is the largest ocean on Earth?");
    strcpy(questions[4].options[0], "Atlantic Ocean");
    strcpy(questions[4].options[1], "Indian Ocean");
    strcpy(questions[4].options[2], "Arctic Ocean");
    strcpy(questions[4].options[3], "Pacific Ocean");
    questions[4].answer_index = 3;

    // Fill the rest with dummy data or leave empty
}

int ask_question(Question question) {
    printf("\n%s\n", question.question);
    for (int i = 0; i < MAX_OPTIONS; i++) {
        printf("%d. %s\n", i + 1, question.options[i]);
    }
    
    int answer;
    printf("Enter your choice (1-%d): ", MAX_OPTIONS);
    scanf("%d", &answer);
    
    return (answer - 1) == question.answer_index;
}

int main() {
    Question questions[MAX_QUESTIONS];
    int score = 0, num_questions = 5; // Adjust the number of questions based on added ones

    srand(time(NULL)); // Initialize random number generation
    generate_questions(questions);

    printf("Welcome to the Quiz Game!\n");
    printf("You will be asked %d questions. Try to get the highest score possible!\n", num_questions);

    for (int i = 0; i < num_questions; i++) {
        printf("\nQuestion %d:\n", i + 1);
        if (ask_question(questions[i])) {
            printf("Correct!\n");
            score++;
        } else {
            printf("Wrong! The correct answer was %s\n", questions[i].options[questions[i].answer_index]);
        }
    }

    printf("\nYou scored %d out of %d.\n", score, num_questions);
    printf("Thank you for playing!\n");
    
    return 0;
}