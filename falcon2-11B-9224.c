//Falcon2-11B DATASET v1.0 Category: Table Game ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

struct Player {
    int id;
    char name[50];
    int score;
};

struct Table {
    int num_players;
    struct Player players[100];
};

void init_table(struct Table* table) {
    table->num_players = 0;
    for (int i = 0; i < 100; i++) {
        table->players[i].id = i + 1;
        table->players[i].name[0] = 'P';
        table->players[i].name[1] = 'L';
        table->players[i].name[2] = '\0';
        table->players[i].score = 0;
    }
}

void print_table(struct Table* table) {
    printf("Players: ");
    for (int i = 0; i < table->num_players; i++) {
        printf("%d ", table->players[i].id);
    }
    printf("\n");
}

void play_game(struct Table* table) {
    int player1_id = table->num_players + 1;
    int player2_id = table->num_players + 2;

    struct Player player1 = table->players[player1_id - 1];
    struct Player player2 = table->players[player2_id - 1];

    srand(time(NULL));

    printf("Player %d: ", player1_id);
    int roll1 = (rand() % 6) + 1;
    printf("%d\n", roll1);

    printf("Player %d: ", player2_id);
    int roll2 = (rand() % 6) + 1;
    printf("%d\n", roll2);

    if (roll1 > roll2) {
        player1.score++;
        printf("Player %d wins!\n", player1_id);
    } else if (roll2 > roll1) {
        player2.score++;
        printf("Player %d wins!\n", player2_id);
    } else {
        printf("It's a tie!\n");
    }

    table->num_players++;
    table->players[table->num_players - 1] = player1;
    table->players[table->num_players] = player2;
}

int main() {
    struct Table table;
    init_table(&table);

    while (table.num_players < 100) {
        play_game(&table);
        print_table(&table);
    }

    return 0;
}