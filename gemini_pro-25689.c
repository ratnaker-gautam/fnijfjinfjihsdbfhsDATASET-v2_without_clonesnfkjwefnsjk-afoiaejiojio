//GEMINI-pro DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PLAYERS 4
#define MAX_WORD_LENGTH 20

typedef struct {
    char name[MAX_WORD_LENGTH];
    int score;
} player_t;

int levenshtein_distance(char *str1, char *str2) {
    int len1 = strlen(str1);
    int len2 = strlen(str2);

    int matrix[len1 + 1][len2 + 1];

    for (int i = 0; i <= len1; i++) {
        matrix[i][0] = i;
    }
    for (int j = 0; j <= len2; j++) {
        matrix[0][j] = j;
    }

    for (int i = 1; i <= len1; i++) {
        for (int j = 1; j <= len2; j++) {
            int cost = (str1[i - 1] == str2[j - 1]) ? 0 : 1;
            int min = matrix[i - 1][j] + 1;  // deletion
            if (matrix[i][j - 1] + 1 < min) { min = matrix[i][j - 1] + 1; }  // insertion
            if (matrix[i - 1][j - 1] + cost < min) { min = matrix[i - 1][j - 1] + cost; }  // substitution
            matrix[i][j] = min;
        }
    }

    return matrix[len1][len2];
}

int main() {
    int num_players;
    printf("Enter the number of players (1-%d): ", MAX_PLAYERS);
    scanf("%d", &num_players);

    if (num_players < 1 || num_players > MAX_PLAYERS) {
        printf("Invalid number of players.\n");
        return 1;
    }

    player_t players[MAX_PLAYERS];

    for (int i = 0; i < num_players; i++) {
        printf("Enter player %d's name: ", i + 1);
        scanf("%s", players[i].name);
        players[i].score = 0;
    }

    char target_word[MAX_WORD_LENGTH];
    printf("Enter the target word: ");
    scanf("%s", target_word);

    int round = 1;
    while (round <= 3) {
        printf("Round %d:\n", round);

        for (int i = 0; i < num_players; i++) {
            char guess[MAX_WORD_LENGTH];
            printf("%s, enter your guess: ", players[i].name);
            scanf("%s", guess);

            int distance = levenshtein_distance(guess, target_word);
            printf("%s: Your guess is %d character(s) away from the target word.\n", players[i].name, distance);

            if (distance == 0) {
                players[i].score += 3;
                printf("%s wins this round!\n", players[i].name);
            } else if (distance <= 2) {
                players[i].score += 2;
            } else if (distance <= 4) {
                players[i].score += 1;
            }
        }

        round++;
    }

    printf("Final scores:\n");
    for (int i = 0; i < num_players; i++) {
        printf("%s: %d points\n", players[i].name, players[i].score);
    }

    int max_score = 0;
    int winner_index = -1;
    for (int i = 0; i < num_players; i++) {
        if (players[i].score > max_score) {
            max_score = players[i].score;
            winner_index = i;
        }
    }

    if (winner_index != -1) {
        printf("The winner is %s with %d points!\n", players[winner_index].name, max_score);
    } else {
        printf("It's a tie!\n");
    }

    return 0;
}