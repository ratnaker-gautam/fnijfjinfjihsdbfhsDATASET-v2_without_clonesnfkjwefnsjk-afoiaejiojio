//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: lively
#include <stdio.h>
#include <string.h>

#define MAX_QUESTIONS 5
#define BUFFER_SIZE 100

typedef struct {
    char question[BUFFER_SIZE];
    char answer[BUFFER_SIZE];
} QuizQuestion;

void initializeQuestions(QuizQuestion *questions) {
    strcpy(questions[0].question, "What is the atomic number of Hydrogen?");
    strcpy(questions[0].answer, "1");
    
    strcpy(questions[1].question, "Which element has the symbol 'Fe'?");
    strcpy(questions[1].answer, "Iron");
    
    strcpy(questions[2].question, "What is the chemical symbol for Gold?");
    strcpy(questions[2].answer, "Au");
    
    strcpy(questions[3].question, "Which element is a noble gas with the symbol 'Ne'?");
    strcpy(questions[3].answer, "Neon");
    
    strcpy(questions[4].question, "What is the atomic number of Carbon?");
    strcpy(questions[4].answer, "6");
}

void runQuiz(QuizQuestion *questions) {
    int score = 0;
    char userAnswer[BUFFER_SIZE];
    
    printf("Welcome to the Periodic Table Quiz!\n");
    printf("Let's see how much you know...\n\n");

    for (int i = 0; i < MAX_QUESTIONS; i++) {
        printf("Q%d: %s\n", i + 1, questions[i].question);
        printf("Your Answer: ");
        fgets(userAnswer, BUFFER_SIZE, stdin);
        userAnswer[strcspn(userAnswer, "\n")] = 0;  // Remove newline character
        
        if (strcasecmp(userAnswer, questions[i].answer) == 0) {
            printf("Correct! Well done.\n\n");
            score++;
        } else {
            printf("Incorrect. The correct answer was: %s\n\n", questions[i].answer);
        }
    }

    printf("Quiz Over! Your total score is: %d out of %d\n", score, MAX_QUESTIONS);
}

int main() {
    QuizQuestion questions[MAX_QUESTIONS];

    initializeQuestions(questions);
    runQuiz(questions);

    printf("Thanks for playing! Keep learning about the elements!\n");
    return 0;
}