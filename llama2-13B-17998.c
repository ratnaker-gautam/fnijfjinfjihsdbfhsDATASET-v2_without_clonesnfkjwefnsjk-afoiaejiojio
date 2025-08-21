//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/time.h>

#define PLAYERS 4
#define CATEGORIES 5

struct player {
    char name[50];
    int score;
};

struct category {
    char name[50];
    int points[PLAYERS];
};

struct game {
    int round;
    struct category categories[CATEGORIES];
    struct player players[PLAYERS];
};

void init_game(struct game *game) {
    for (int i = 0; i < PLAYERS; i++) {
        game->players[i].score = 0;
        strcpy(game->players[i].name, "Player ");
        strcat(game->players[i].name, i + 1);
    }

    for (int i = 0; i < CATEGORIES; i++) {
        game->categories[i].points[0] = 100;
        game->categories[i].points[1] = 80;
        game->categories[i].points[2] = 60;
        game->categories[i].points[3] = 40;
        game->categories[i].points[4] = 20;
    }
}

void print_category(struct category *category) {
    printf("Category: %s\n", category->name);
    for (int i = 0; i < PLAYERS; i++) {
        printf("%d: %d\n", i + 1, category->points[i]);
    }
}

void print_leaderboard(struct game *game) {
    for (int i = 0; i < PLAYERS; i++) {
        printf("%d. %s - %d points\n", i + 1, game->players[i].name, game->players[i].score);
    }
}

void play_round(struct game *game) {
    for (int i = 0; i < CATEGORIES; i++) {
        struct category *category = game->categories + i;
        int player_choice;
        do {
            printf("Enter choice (1-%d): ", category->points[0]);
            scanf("%d", &player_choice);
        } while (player_choice < 1 || player_choice > category->points[0]);

        int correct_answer = category->points[player_choice - 1];
        for (int j = 0; j < PLAYERS; j++) {
            game->players[j].score += correct_answer * category->points[j];
        }

        printf("Correct answer: %d\n", correct_answer);
    }

    game->round++;
    if (game->round == 5) {
        print_leaderboard(game);
        game->round = 0;
    }
}

int main() {
    struct game game;
    init_game(&game);

    while (1) {
        play_round(&game);
    }

    return 0;
}