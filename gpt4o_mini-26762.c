//GPT-4o-mini DATASET v1.0 Category: Memory management ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PLAYERS 10
#define MAX_QUESTIONS 5

typedef struct {
    char name[50];
    int score;
} Player;

typedef struct {
    char question[100];
    char answer[50];
} QuizQuestion;

QuizQuestion questions[MAX_QUESTIONS] = {
    {"What is the capital of France?", "Paris"},
    {"What is 2 + 2?", "4"},
    {"What is the color of the sky?", "Blue"},
    {"What planet is known as the Red Planet?", "Mars"},
    {"What is the largest mammal?", "Blue Whale"}
};

void display_questions() {
    for (int i = 0; i < MAX_QUESTIONS; i++) {
        printf("Q%d: %s\n", i + 1, questions[i].question);
    }
}

void play_game(Player* players, int player_count) {
    char answer[50];
    
    for (int i = 0; i < player_count; i++) {
        printf("\n%s, it's your turn!\n", players[i].name);
        for (int j = 0; j < MAX_QUESTIONS; j++) {
            printf("Q%d: %s\n", j + 1, questions[j].question);
            printf("Your answer: ");
            fgets(answer, sizeof(answer), stdin);
            answer[strcspn(answer, "\n")] = 0;  // Remove newline character

            if (strcmp(answer, questions[j].answer) == 0) {
                printf("Correct!\n");
                players[i].score++;
            } else {
                printf("Wrong! The correct answer was: %s\n", questions[j].answer);
            }
        }
    }
}

void display_scores(Player* players, int player_count) {
    printf("\nFinal Scores:\n");
    for (int i = 0; i < player_count; i++) {
        printf("%s: %d\n", players[i].name, players[i].score);
    }
}

int main() {
    Player* players = (Player*)malloc(MAX_PLAYERS * sizeof(Player));
    int player_count = 0;
    char another_player[3];

    if (players == NULL) {
        fprintf(stderr, "Memory allocation failed!");
        return 1;
    }

    do {
        if (player_count >= MAX_PLAYERS) {
            printf("Maximum number of players reached.\n");
            break;
        }

        printf("Enter player name: ");
        fgets(players[player_count].name, sizeof(players[player_count].name), stdin);
        players[player_count].name[strcspn(players[player_count].name, "\n")] = 0; // Remove newline
        players[player_count].score = 0;
        player_count++;

        printf("Add another player? (yes/no): ");
        fgets(another_player, sizeof(another_player), stdin);
        another_player[strcspn(another_player, "\n")] = 0; // Remove newline
    } while (strcmp(another_player, "yes") == 0 && player_count < MAX_PLAYERS);

    display_questions();
    play_game(players, player_count);
    display_scores(players, player_count);

    free(players);  // Free the allocated memory
    return 0;
}