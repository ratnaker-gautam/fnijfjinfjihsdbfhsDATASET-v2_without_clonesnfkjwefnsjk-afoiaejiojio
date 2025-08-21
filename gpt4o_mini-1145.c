//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_QUESTIONS 5
#define MAX_OPTION 4

typedef struct {
    char question[256];
    char options[MAX_OPTION][100];
    int answer; // Index of the correct option
} QuizQuestion;

void initializeQuestions(QuizQuestion questions[]) {
    strcpy(questions[0].question, "What is the capital of France?");
    strcpy(questions[0].options[0], "Berlin");
    strcpy(questions[0].options[1], "Madrid");
    strcpy(questions[0].options[2], "Paris");
    strcpy(questions[0].options[3], "Rome");
    questions[0].answer = 2;

    strcpy(questions[1].question, "Which planet is known as the Red Planet?");
    strcpy(questions[1].options[0], "Earth");
    strcpy(questions[1].options[1], "Mars");
    strcpy(questions[1].options[2], "Jupiter");
    strcpy(questions[1].options[3], "Saturn");
    questions[1].answer = 1;

    strcpy(questions[2].question, "What is the largest ocean on Earth?");
    strcpy(questions[2].options[0], "Atlantic Ocean");
    strcpy(questions[2].options[1], "Indian Ocean");
    strcpy(questions[2].options[2], "Arctic Ocean");
    strcpy(questions[2].options[3], "Pacific Ocean");
    questions[2].answer = 3;

    strcpy(questions[3].question, "Who wrote 'Hamlet'?");
    strcpy(questions[3].options[0], "Mark Twain");
    strcpy(questions[3].options[1], "Charles Dickens");
    strcpy(questions[3].options[2], "William Shakespeare");
    strcpy(questions[3].options[3], "J.K. Rowling");
    questions[3].answer = 2;

    strcpy(questions[4].question, "What is the hardest natural substance on Earth?");
    strcpy(questions[4].options[0], "Gold");
    strcpy(questions[4].options[1], "Steel");
    strcpy(questions[4].options[2], "Diamond");
    strcpy(questions[4].options[3], "Quartz");
    questions[4].answer = 2;
}

void askQuestion(QuizQuestion question) {
    printf("%s\n", question.question);
    for (int i = 0; i < MAX_OPTION; i++) {
        printf("%d. %s\n", i + 1, question.options[i]);
    }
}

int getAnswer() {
    int answer;
    printf("Your answer (1-%d): ", MAX_OPTION);
    scanf("%d", &answer);
    while(answer < 1 || answer > MAX_OPTION) {
        printf("Invalid answer. Try again: ");
        scanf("%d", &answer);
    }
    return answer - 1; // Convert to zero-based index
}

int main() {
    QuizQuestion questions[MAX_QUESTIONS];
    initializeQuestions(questions);

    int score = 0;
    srand(time(NULL)); // Seed random number generator

    printf("Welcome to the Quiz Game!\n");
    
    for (int i = 0; i < MAX_QUESTIONS; i++) {
        int randomIndex = rand() % MAX_QUESTIONS; // Randomly choose a question
        askQuestion(questions[randomIndex]);
        int userAnswer = getAnswer();
        
        if (userAnswer == questions[randomIndex].answer) {
            printf("Correct!\n");
            score++;
        } else {
            printf("Incorrect. The correct answer was: %s\n", questions[randomIndex].options[questions[randomIndex].answer]);
        }
        printf("\n");
    }

    printf("Your total score is: %d out of %d\n", score, MAX_QUESTIONS);
    printf("Thank you for playing the Quiz Game!\n");

    return 0;
}