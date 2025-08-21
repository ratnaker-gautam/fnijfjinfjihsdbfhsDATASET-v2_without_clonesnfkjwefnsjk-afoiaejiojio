//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 10
#define MAX_OPTIONS 4
#define MAX_NAME_LEN 50

typedef struct {
    char question[256];
    char options[MAX_OPTIONS][100];
    int correctAnswer;
} Question;

typedef struct {
    char name[MAX_NAME_LEN];
    int score;
} Participant;

void displayWelcomeMessage() {
    printf("Welcome to the Online Examination System\n");
    printf("In the style of Sherlock Holmes, process to unveil the truth...\n");
    printf("-------------------------------------------------------------\n");
}

void displayQuestion(Question q, int number) {
    printf("Question %d: %s\n", number + 1, q.question);
    for (int i = 0; i < MAX_OPTIONS; i++) {
        printf("   Option %d: %s\n", i + 1, q.options[i]);
    }
}

int getAnswer() {
    int answer;
    printf("Select your answer (1-%d): ", MAX_OPTIONS);
    scanf("%d", &answer);
    return answer;
}

void evaluateAnswers(Participant *p, Question questions[]) {
    for (int i = 0; i < MAX_QUESTIONS; i++) {
        displayQuestion(questions[i], i);
        int answer = getAnswer();
        
        if (answer == questions[i].correctAnswer + 1) {
            printf("Correct!\n\n");
            p->score++;
        } else {
            printf("Wrong! The correct answer was Option %d.\n\n", questions[i].correctAnswer + 1);
        }
    }
}

void displayScore(Participant p) {
    printf("Examination Complete!\n");
    printf("User: %s\n", p.name);
    printf("Your score: %d out of %d\n", p.score, MAX_QUESTIONS);
    printf("Thank you for taking the exam!\n");
}

void setupQuestions(Question questions[]) {
    strcpy(questions[0].question, "What is the capital of France?");
    strcpy(questions[0].options[0], "Berlin");
    strcpy(questions[0].options[1], "London");
    strcpy(questions[0].options[2], "Paris");
    strcpy(questions[0].options[3], "Madrid");
    questions[0].correctAnswer = 2;

    strcpy(questions[1].question, "Which planet is known as the Red Planet?");
    strcpy(questions[1].options[0], "Earth");
    strcpy(questions[1].options[1], "Mars");
    strcpy(questions[1].options[2], "Jupiter");
    strcpy(questions[1].options[3], "Saturn");
    questions[1].correctAnswer = 1;

    strcpy(questions[2].question, "Who wrote 'Hamlet'?");
    strcpy(questions[2].options[0], "Charles Dickens");
    strcpy(questions[2].options[1], "William Shakespeare");
    strcpy(questions[2].options[2], "J.K. Rowling");
    strcpy(questions[2].options[3], "Mark Twain");
    questions[2].correctAnswer = 1;

    strcpy(questions[3].question, "What is the largest mammal?");
    strcpy(questions[3].options[0], "Elephant");
    strcpy(questions[3].options[1], "Blue Whale");
    strcpy(questions[3].options[2], "Giraffe");
    strcpy(questions[3].options[3], "Killer Whale");
    questions[3].correctAnswer = 1;

    strcpy(questions[4].question, "What element does 'O' represent in the periodic table?");
    strcpy(questions[4].options[0], "Gold");
    strcpy(questions[4].options[1], "Oxygen");
    strcpy(questions[4].options[2], "Silver");
    strcpy(questions[4].options[3], "Iron");
    questions[4].correctAnswer = 1;

    strcpy(questions[5].question, "How many continents are there?");
    strcpy(questions[5].options[0], "5");
    strcpy(questions[5].options[1], "6");
    strcpy(questions[5].options[2], "7");
    strcpy(questions[5].options[3], "8");
    questions[5].correctAnswer = 2;

    strcpy(questions[6].question, "Which gas do plants absorb from the atmosphere?");
    strcpy(questions[6].options[0], "Oxygen");
    strcpy(questions[6].options[1], "Carbon Dioxide");
    strcpy(questions[6].options[2], "Nitrogen");
    strcpy(questions[6].options[3], "Hydrogen");
    questions[6].correctAnswer = 1;

    strcpy(questions[7].question, "What is the currency of Japan?");
    strcpy(questions[7].options[0], "Yuan");
    strcpy(questions[7].options[1], "Won");
    strcpy(questions[7].options[2], "Yen");
    strcpy(questions[7].options[3], "Ringgit");
    questions[7].correctAnswer = 2;

    strcpy(questions[8].question, "In which year did the Titanic sink?");
    strcpy(questions[8].options[0], "1911");
    strcpy(questions[8].options[1], "1912");
    strcpy(questions[8].options[2], "1913");
    strcpy(questions[8].options[3], "1914");
    questions[8].correctAnswer = 1;

    strcpy(questions[9].question, "What is the boiling point of water?");
    strcpy(questions[9].options[0], "100 degrees Celsius");
    strcpy(questions[9].options[1], "90 degrees Celsius");
    strcpy(questions[9].options[2], "110 degrees Celsius");
    strcpy(questions[9].options[3], "80 degrees Celsius");
    questions[9].correctAnswer = 0;
}

int main() {
    Participant participant;
    Question questions[MAX_QUESTIONS];

    displayWelcomeMessage();

    printf("Before we begin, please enter your name: ");
    fgets(participant.name, MAX_NAME_LEN, stdin);
    participant.name[strcspn(participant.name, "\n")] = 0;  // Remove newline
    participant.score = 0;

    setupQuestions(questions);
    evaluateAnswers(&participant, questions);
    displayScore(participant);

    return 0;
}