//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_QUESTIONS 10
#define MAX_CATEGORY 5
#define MAX_ANSWER_LENGTH 100

typedef struct {
    char question[MAX_ANSWER_LENGTH];
    char options[4][MAX_ANSWER_LENGTH];
    char correctAnswer;
} QuizQuestion;

typedef struct {
    char name[MAX_ANSWER_LENGTH];
    int score;
    int totalQuestions;
} Player;

void displayInstructions() {
    printf("Welcome to the Quiz Application!\n");
    printf("You can choose from categories and answer multiple-choice questions.\n");
    printf("You will be scored based on correct answers. Good luck!\n\n");
}

void displayCategories() {
    printf("Available Categories:\n");
    printf("1. General Knowledge\n");
    printf("2. Science\n");
    printf("3. History\n");
    printf("4. Geography\n");
    printf("5. Mathematics\n");
    printf("Enter the category number you wish to play (1-%d): ", MAX_CATEGORY);
}

void getQuizQuestions(QuizQuestion questions[MAX_QUESTIONS], int category) {
    // General Knowledge
    if (category == 1) {
        QuizQuestion categoryQuestions[] = {
            {"What is the capital of France?", {"A) Paris", "B) London", "C) Berlin", "D) Madrid"}, 'A'},
            {"What is the largest ocean on Earth?", {"A) Atlantic", "B) Indian", "C) Arctic", "D) Pacific"}, 'D'},
            {"Who wrote 'Hamlet'?", {"A) Shakespeare", "B) Dickens", "C) Tolkien", "D) Austen"}, 'A'},
        };
        int i;
        for (i = 0; i < 3; i++) {
            questions[i] = categoryQuestions[i];
        }
        // Fill remaining with dummy data for consistency
        for (; i < MAX_QUESTIONS; i++) {
            questions[i] = (QuizQuestion){"", {"", "", "", ""}, ' '};
        }
    }
    // Science
    else if (category == 2) {
        QuizQuestion categoryQuestions[] = {
            {"What is the chemical symbol for water?", {"A) O2", "B) H2O", "C) CO2", "D) N2"}, 'B'},
            {"What planet is known as the Red Planet?", {"A) Earth", "B) Jupiter", "C) Mars", "D) Venus"}, 'C'},
            {"What is the speed of light?", {"A) 300,000 km/s", "B) 150,000 km/s", "C) 400,000 km/s", "D) 200,000 km/s"}, 'A'},
        };
        int i;
        for (i = 0; i < 3; i++) {
            questions[i] = categoryQuestions[i];
        }
        // Fill remaining with dummy data
        for (; i < MAX_QUESTIONS; i++) {
            questions[i] = (QuizQuestion){"", {"", "", "", ""}, ' '};
        }
    }
    // Add more categories here as needed
}

void playQuiz(Player *player, int category) {
    QuizQuestion questions[MAX_QUESTIONS];
    getQuizQuestions(questions, category);

    printf("\nStarting the quiz for %s...\n", player->name);
    player->score = 0;

    for (int i = 0; i < 3; i++) {
        printf("\nQuestion %d: %s\n", i + 1, questions[i].question);
        for (int j = 0; j < 4; j++) {
            printf("%s\n", questions[i].options[j]);
        }

        char answer;
        printf("Your answer: ");
        scanf(" %c", &answer);
        
        if (answer == questions[i].correctAnswer) {
            printf("Correct!\n");
            player->score++;
        } else {
            printf("Wrong! The correct answer was %c\n", questions[i].correctAnswer);
        }
        player->totalQuestions++;
    }

    printf("\nQuiz finished! Your score: %d out of %d.\n", player->score, player->totalQuestions);
}

int main() {
    srand(time(NULL));
    Player player;
    player.totalQuestions = 0;

    displayInstructions();
    
    printf("Enter your name: ");
    scanf("%s", player.name);
    
    int category;
    displayCategories();
    scanf("%d", &category);

    if (category < 1 || category > MAX_CATEGORY) {
        printf("Invalid category selected. Exiting...\n");
        return 1;
    }

    playQuiz(&player, category);

    return 0;
}