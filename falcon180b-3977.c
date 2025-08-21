//Falcon-180B DATASET v1.0 Category: Table Game ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

struct Player {
    char name[20];
    int score;
};

void init_players(struct Player players[], int num_players) {
    for (int i = 0; i < num_players; i++) {
        sprintf(players[i].name, "Player %d", i + 1);
        players[i].score = 0;
    }
}

int roll_dice() {
    return rand() % 6 + 1;
}

void move_player(struct Player* player, int steps) {
    player->score += steps;
    if (player->score > 100) {
        player->score -= 100;
    }
}

int main() {
    srand(time(NULL));

    int num_players;
    printf("Enter the number of players: ");
    scanf("%d", &num_players);

    struct Player players[num_players];
    init_players(players, num_players);

    int current_player = 0;
    while (1) {
        system("clear");
        printf("Current player: %s\n", players[current_player].name);
        printf("Score: %d\n", players[current_player].score);

        int choice;
        printf("Choose an action:\n");
        printf("1. Roll the dice\n");
        printf("2. Move forward\n");
        printf("3. Quit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            int roll = roll_dice();
            printf("You rolled a %d!\n", roll);
            move_player(&players[current_player], roll);
            break;
        case 2:
            int steps;
            printf("How many steps do you want to move? ");
            scanf("%d", &steps);
            move_player(&players[current_player], steps);
            break;
        case 3:
            printf("Thanks for playing!\n");
            return 0;
        default:
            printf("Invalid choice.\n");
        }

        current_player = (current_player + 1) % num_players;
    }

    return 0;
}