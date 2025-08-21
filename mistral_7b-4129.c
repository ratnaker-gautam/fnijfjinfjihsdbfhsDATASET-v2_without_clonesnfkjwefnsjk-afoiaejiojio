//MISTRAL-7B DATASET v1.0 Category: Dice Roller ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define _CRT_SECURE_NO_WARNINGS

typedef struct {
    char name[10];
    int dice[6];
} Player;

void roll_dice(Player* player) {
    for (int i = 0; i < 6; i++) {
        player->dice[i] = rand() % 6 + 1;
    }
}

int main() {
    srand(time(NULL));

    Player players[3] = {{"The Cosmic Dice-Maverick", {0, 0, 0, 0, 0, 0}},
                        {"The Quantum Chaosbringer", {0, 0, 0, 0, 0, 0}},
                        {"The Mysterious Rollercoaster", {0, 0, 0, 0, 0, 0}}};

    for (int round = 0; round < 10; round++) {
        for (int i = 0; i < 3; i++) {
            roll_dice(&players[i]);
            printf("\n%s rolled: ", players[i].name);
            for (int die = 0; die < 6; die++) {
                printf("%d ", players[i].dice[die]);
            }
            printf("\n");
        }
    }

    int highest_score = 0;
    int winning_player_index = 0;

    for (int i = 0; i < 3; i++) {
        int player_score = 0;
        for (int die = 0; die < 6; die++) {
            player_score += players[i].dice[die];
        }
        if (player_score > highest_score) {
            highest_score = player_score;
            winning_player_index = i;
        }
    }

    printf("\n%s has won the game with a score of %d!\n", players[winning_player_index].name, highest_score);

    return 0;
}