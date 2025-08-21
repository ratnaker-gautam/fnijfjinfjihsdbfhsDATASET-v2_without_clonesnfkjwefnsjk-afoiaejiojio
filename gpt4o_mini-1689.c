//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 10
#define MAX_OPTION_LENGTH 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char question[MAX_OPTION_LENGTH];
    char options[4][MAX_OPTION_LENGTH];
    int answer; // 1 for option A, 2 for option B, etc.
} Question;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int score;
} Participant;

void display_question(Question q) {
    printf("Question: %s\n", q.question);
    printf("1. %s\n", q.options[0]);
    printf("2. %s\n", q.options[1]);
    printf("3. %s\n", q.options[2]);
    printf("4. %s\n", q.options[3]);
}

void take_exam(Question questions[], int num_questions) {
    Participant participant;
    participant.score = 0;

    printf("Enter your name: ");
    fgets(participant.name, MAX_NAME_LENGTH, stdin);
    participant.name[strcspn(participant.name, "\n")] = 0; // Remove newline

    for (int i = 0; i < num_questions; i++) {
        display_question(questions[i]);
        printf("Your answer (1-4): ");
        int answer;
        scanf("%d", &answer);
        if (answer == questions[i].answer) {
            printf("Correct answer!\n");
            participant.score++;
        } else {
            printf("Wrong answer. The correct answer was %d.\n", questions[i].answer);
        }

        printf("\n");
    }

    printf("Thank you for participating, %s! Your score is: %d out of %d\n", participant.name, participant.score, num_questions);
}

int main() {
    Question questions[MAX_QUESTIONS] = {
        {"What is the capital of France?", {"Berlin", "Madrid", "Paris", "Rome"}, 3},
        {"Which planet is known as the Red Planet?", {"Earth", "Mars", "Jupiter", "Venus"}, 2},
        {"What is 2 + 2?", {"3", "4", "5", "6"}, 2},
        {"What language is primarily spoken in Brazil?", {"Spanish", "English", "Portuguese", "French"}, 3},
        {"What is the largest mammal in the world?", {"Elephant", "Blue Whale", "Giraffe", "Shark"}, 2},
        {"What element does 'O' represent on the periodic table?", {"Gold", "Oxygen", "Hydrogen", "Silver"}, 2},
        {"What is the hardest natural substance on Earth?", {"Gold", "Diamond", "Iron", "Silver"}, 2},
        {"Who wrote 'Romeo and Juliet'?", {"Charles Dickens", "Mark Twain", "William Shakespeare", "Ernest Hemingway"}, 3},
        {"What is the smallest prime number?", {"0", "1", "2", "3"}, 3},
        {"What is the boiling point of water?", {"100C", "0C", "50C", "25C"}, 1},
    };

    take_exam(questions, MAX_QUESTIONS);

    return 0;
}