//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 10

typedef struct {
    char question[256];
    char options[4][100];
    char answer;
} Question;

void initializeQuestions(Question *q) {
    strcpy(q[0].question, "What is the capital of France?");
    strcpy(q[0].options[0], "A) Berlin");
    strcpy(q[0].options[1], "B) London");
    strcpy(q[0].options[2], "C) Paris");
    strcpy(q[0].options[3], "D) Madrid");
    q[0].answer = 'C';

    strcpy(q[1].question, "Which planet is known as the Red Planet?");
    strcpy(q[1].options[0], "A) Earth");
    strcpy(q[1].options[1], "B) Mars");
    strcpy(q[1].options[2], "C) Jupiter");
    strcpy(q[1].options[3], "D) Saturn");
    q[1].answer = 'B';

    strcpy(q[2].question, "What is the largest mammal in the world?");
    strcpy(q[2].options[0], "A) Elephant");
    strcpy(q[2].options[1], "B) Blue Whale");
    strcpy(q[2].options[2], "C) Giraffe");
    strcpy(q[2].options[3], "D) Shark");
    q[2].answer = 'B';

    strcpy(q[3].question, "What is the smallest prime number?");
    strcpy(q[3].options[0], "A) 0");
    strcpy(q[3].options[1], "B) 1");
    strcpy(q[3].options[2], "C) 2");
    strcpy(q[3].options[3], "D) 3");
    q[3].answer = 'C';

    strcpy(q[4].question, "Who wrote 'Romeo and Juliet'?");
    strcpy(q[4].options[0], "A) Charles Dickens");
    strcpy(q[4].options[1], "B) William Shakespeare");
    strcpy(q[4].options[2], "C) Leo Tolstoy");
    strcpy(q[4].options[3], "D) Mark Twain");
    q[4].answer = 'B';

    // Initialize additional questions as needed...
    // For simplicity, only 5 questions are initialized.
}

void displayQuestion(Question q) {
    printf("%s\n", q.question);
    for (int i = 0; i < 4; i++) {
        printf("%s\n", q.options[i]);
    }
}

char getAnswer() {
    char answer;
    printf("Enter your answer (A/B/C/D): ");
    scanf(" %c", &answer);
    return answer;
}

void showResults(int score, int total) {
    printf("Thank you for participating in the quiz!\n");
    printf("Your score: %d out of %d\n", score, total);
    float percentage = ((float)score / total) * 100;
    printf("Your percentage: %.2f%%\n\n", percentage);
    
    if (percentage >= 80) {
        printf("Excellent work!\n");
    } else if (percentage >= 50) {
        printf("Good effort! Keep it up!\n");
    } else {
        printf("Don't be discouraged! Keep learning!\n");
    }
}

int main() {
    Question questions[MAX_QUESTIONS];
    initializeQuestions(questions);

    int score = 0;
    for (int i = 0; i < 5; i++) { // Change the loop to MAX_QUESTIONS to include all questions initialized
        printf("Question %d:\n", i + 1);
        displayQuestion(questions[i]);

        char userAnswer = getAnswer();
        if (userAnswer == questions[i].answer) {
            printf("Correct! Well done!\n");
            score++;
        } else {
            printf("Oops! The correct answer was %c.\n", questions[i].answer);
        }
        printf("\n");
    }

    showResults(score, 5); // Change 5 to MAX_QUESTIONS if more questions are initialized

    printf("Thank you for taking the quiz! Have a wonderful day!\n");
    return 0;
}