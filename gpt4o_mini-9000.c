//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5
#define PLAYERS 2
#define NUMBERS_POOL 75

typedef struct {
    int card[BINGO_SIZE][BINGO_SIZE];
    int marked[BINGO_SIZE][BINGO_SIZE];
    char name[20];
} Player;

void initialize_player(Player *player, const char* name) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            player->card[i][j] = 0;
            player->marked[i][j] = 0;
        }
    }
    strncpy(player->name, name, sizeof(player->name));
}

void generate_card(Player *player) {
    int nums[BINGO_SIZE][NUMBERS_POOL / BINGO_SIZE] = {0};
    for (int col = 0; col < BINGO_SIZE; col++) {
        int start = col * 15 + 1;
        for (int i = 0; i < BINGO_SIZE; i++) {
            int num;
            do {
                num = rand() % 15 + start;
            } while (nums[col][num - start] == 1);
            nums[col][num - start] = 1;
            player->card[i][col] = num;
        }
    }
    player->card[2][2] = 0; // Free space
}

void print_card(Player *player) {
    printf("Bingo Card for %s:\n", player->name);
    printf(" B   I   N   G   O\n");
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (player->card[i][j] == 0) {
                printf(" *  "); // Free space
            } else {
                printf("%2d  ", player->card[i][j]);
            }
        }
        printf("\n");
    }
    printf("\n");
}

void mark_number(Player *player, int number) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (player->card[i][j] == number) {
                player->marked[i][j] = 1;
            }
        }
    }
}

int check_winner(Player *player) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        if ((player->marked[i][0] + player->marked[i][1] + player->marked[i][2] +
             player->marked[i][3] + player->marked[i][4]) == BINGO_SIZE) {
            return 1; // Winner found in a row
        }
        if ((player->marked[0][i] + player->marked[1][i] + player->marked[2][i] +
             player->marked[3][i] + player->marked[4][i]) == BINGO_SIZE) {
            return 1; // Winner found in a column
        }
    }

    if ((player->marked[0][0] + player->marked[1][1] + player->marked[2][2] +
         player->marked[3][3] + player->marked[4][4]) == BINGO_SIZE) {
        return 1; // Winner found in diagonal
    }
    
    if ((player->marked[0][4] + player->marked[1][3] + player->marked[2][2] +
         player->marked[3][1] + player->marked[4][0]) == BINGO_SIZE) {
        return 1; // Winner found in opposite diagonal
    }

    return 0;
}

void draw_number(int *drawn_numbers, int count) {
    int number;
    do {
        number = rand() % NUMBERS_POOL + 1;
    } while (drawn_numbers[number]);
    drawn_numbers[number] = 1; // Mark the number as drawn
    printf("Number drawn: %d\n", number);
}

int main() {
    srand(time(NULL)); // Seed for randomness
    Player players[PLAYERS];
    int drawn_numbers[NUMBERS_POOL + 1] = {0}; // To track drawn numbers
    int game_over = 0;

    // Initialize players and generate cards
    for (int i = 0; i < PLAYERS; i++) {
        char name[20];
        sprintf(name, "Player %d", i + 1);
        initialize_player(&players[i], name);
        generate_card(&players[i]);
        print_card(&players[i]);
    }

    while (!game_over) {
        draw_number(drawn_numbers, PLAYERS);
        for (int i = 0; i < PLAYERS; i++) {
            mark_number(&players[i], drawn_numbers[0]);
            if (check_winner(&players[i])) {
                printf("%s wins!\n", players[i].name);
                game_over = 1;
                break;
            }
        }
    }

    return 0;
}