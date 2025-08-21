//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>

#define MAX_QUESTIONS 5

typedef struct {
    char question[255];
    char options[4][100];
    char answer;
} Question;

void createQuestions(Question questions[]) {
    // Hardcoded Questions for demonstration
    // This can be enhanced to read from a file or database in a larger application

    snprintf(questions[0].question, sizeof(questions[0].question), "What is the capital of France?");
    snprintf(questions[0].options[0], sizeof(questions[0].options[0]), "A. Berlin");
    snprintf(questions[0].options[1], sizeof(questions[0].options[1]), "B. Madrid");
    snprintf(questions[0].options[2], sizeof(questions[0].options[2]), "C. Paris");
    snprintf(questions[0].options[3], sizeof(questions[0].options[3]), "D. Rome");
    questions[0].answer = 'C';

    snprintf(questions[1].question, sizeof(questions[1].question), "What is 2 + 2?");
    snprintf(questions[1].options[0], sizeof(questions[1].options[0]), "A. 3");
    snprintf(questions[1].options[1], sizeof(questions[1].options[1]), "B. 4");
    snprintf(questions[1].options[2], sizeof(questions[1].options[2]), "C. 5");
    snprintf(questions[1].options[3], sizeof(questions[1].options[3]), "D. 6");
    questions[1].answer = 'B';

    snprintf(questions[2].question, sizeof(questions[2].question), "Which planet is known as the Red Planet?");
    snprintf(questions[2].options[0], sizeof(questions[2].options[0]), "A. Earth");
    snprintf(questions[2].options[1], sizeof(questions[2].options[1]), "B. Mars");
    snprintf(questions[2].options[2], sizeof(questions[2].options[2]), "C. Jupiter");
    snprintf(questions[2].options[3], sizeof(questions[2].options[3]), "D. Venus");
    questions[2].answer = 'B';

    snprintf(questions[3].question, sizeof(questions[3].question), "What is the largest ocean on Earth?");
    snprintf(questions[3].options[0], sizeof(questions[3].options[0]), "A. Atlantic Ocean");
    snprintf(questions[3].options[1], sizeof(questions[3].options[1]), "B. Indian Ocean");
    snprintf(questions[3].options[2], sizeof(questions[3].options[2]), "C. Arctic Ocean");
    snprintf(questions[3].options[3], sizeof(questions[3].options[3]), "D. Pacific Ocean");
    questions[3].answer = 'D';

    snprintf(questions[4].question, sizeof(questions[4].question), "Who wrote 'Hamlet'?");
    snprintf(questions[4].options[0], sizeof(questions[4].options[0]), "A. Charles Dickens");
    snprintf(questions[4].options[1], sizeof(questions[4].options[1]), "B. Mark Twain");
    snprintf(questions[4].options[2], sizeof(questions[4].options[2]), "C. William Shakespeare");
    snprintf(questions[4].options[3], sizeof(questions[4].options[3]), "D. J.K. Rowling");
    questions[4].answer = 'C';
}

void displayQuestion(Question q) {
    printf("%s\n", q.question);
    for (int i = 0; i < 4; i++) {
        printf("%s\n", q.options[i]);
    }
}

void startExam(Question questions[]) {
    char userAnswer;
    int score = 0;

    printf("\nWelcome to the Online Examination System!\n\n");

    for (int i = 0; i < MAX_QUESTIONS; i++) {
        displayQuestion(questions[i]);
        printf("Your answer: ");
        scanf(" %c", &userAnswer);

        if (userAnswer == questions[i].answer) {
            printf("Correct!\n");
            score++;
        } else {
            printf("Incorrect. The correct answer was: %c\n", questions[i].answer);
        }
        printf("\n");
    }
    
    printf("Your final score is: %d out of %d\n", score, MAX_QUESTIONS);
}

int main() {
    Question questions[MAX_QUESTIONS];
    
    createQuestions(questions);
    startExam(questions);
    
    return 0;
}