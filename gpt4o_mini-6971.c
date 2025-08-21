//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 5

struct Question {
    char question[256];
    char options[4][50];
    char answer;
};

struct Question quiz[MAX_QUESTIONS] = {
    {
        "What is the capital of France?",
        {"A) Berlin", "B) Madrid", "C) Paris", "D) Rome"},
        'C'
    },
    {
        "Which planet is known as the Red Planet?",
        {"A) Venus", "B) Earth", "C) Mars", "D) Jupiter"},
        'C'
    },
    {
        "Who wrote 'Hamlet'?",
        {"A) Charles Dickens", "B) William Shakespeare", "C) Mark Twain", "D) J.K. Rowling"},
        'B'
    },
    {
        "What is the largest mammal in the world?",
        {"A) Elephant", "B) Blue Whale", "C) Giraffe", "D) Hippo"},
        'B'
    },
    {
        "Which gas do plants absorb from the atmosphere?",
        {"A) Oxygen", "B) Carbon Dioxide", "C) Nitrogen", "D) Helium"},
        'B'
    }
};

void displayIntroduction() {
    printf("\n***** Welcome to the Online Examination System! *****\n");
    printf("Get ready to test your knowledge!\n\n");
}

void displayQuestion(int i) {
    printf("\nQuestion %d: %s\n", i + 1, quiz[i].question);
    for(int j = 0; j < 4; j++) {
        printf("%s\n", quiz[i].options[j]);
    }
    printf("Please enter your answer (A/B/C/D): ");
}

int getScore(char answers[]) {
    int score = 0;
    for(int i = 0; i < MAX_QUESTIONS; i++) {
        if(answers[i] == quiz[i].answer) {
            score++;
        }
    }
    return score;
}

void displayResult(int score) {
    printf("\n***** Your Results *****\n");
    printf("You scored %d out of %d.\n", score, MAX_QUESTIONS);
    
    if(score == MAX_QUESTIONS) {
        printf("🌟 Excellent! You got a perfect score! 🌟\n");
    } else if(score >= MAX_QUESTIONS / 2) {
        printf("👍 Good job! Keep up the learning! 👍\n");
    } else {
        printf("😟 Don't worry, keep studying and try again! 😟\n");
    }
}

int main() {
    char answers[MAX_QUESTIONS];
    int score;

    displayIntroduction();

    for(int i = 0; i < MAX_QUESTIONS; i++) {
        displayQuestion(i);
        answers[i] = getchar();
        // To clear the newline character from buffer
        while(getchar() != '\n');
    }

    score = getScore(answers);
    displayResult(score);

    printf("\nThank you for participating! Have a wonderful day! 😊\n");
    return 0;
}