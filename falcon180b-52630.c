//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLAYERS 10
#define MAX_CARDS 100

struct player {
    char name[50];
    int score;
};

struct card {
    int num;
    int is_marked;
};

struct game {
    struct player players[MAX_PLAYERS];
    struct card cards[MAX_CARDS];
};

void init_game(struct game *game) {
    int i, j;
    for (i = 0; i < MAX_PLAYERS; i++) {
        game->players[i].score = 0;
    }
    for (i = 0; i < MAX_CARDS; i++) {
        game->cards[i].num = i + 1;
        game->cards[i].is_marked = 0;
    }
}

void draw_card(struct game *game) {
    int num = rand() % MAX_CARDS;
    while (game->cards[num].is_marked) {
        num = rand() % MAX_CARDS;
    }
    game->cards[num].is_marked = 1;
    printf("The number is %d\n", game->cards[num].num);
}

int check_win(struct game *game, int player_num) {
    int i, j;
    for (i = 0; i < game->players[player_num].score; i++) {
        for (j = 0; j < MAX_CARDS; j++) {
            if (game->cards[j].num == i + 1 && game->cards[j].is_marked) {
                return 1;
            }
        }
    }
    return 0;
}

void play_bingo(struct game *game) {
    int i, j, player_num;
    char name[50];
    printf("Enter your name: ");
    scanf("%s", name);
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (game->players[i].name[0] == '\0') {
            strcpy(game->players[i].name, name);
            player_num = i;
            break;
        }
    }
    while (1) {
        draw_card(game);
        if (check_win(game, player_num)) {
            printf("%s wins!\n", game->players[player_num].name);
            break;
        }
    }
}

int main() {
    srand(time(0));
    struct game game;
    init_game(&game);
    int num_players;
    printf("Enter the number of players: ");
    scanf("%d", &num_players);
    if (num_players > MAX_PLAYERS) {
        printf("Too many players!\n");
        return 1;
    }
    play_bingo(&game);
    return 0;
}