//LLAMA2-13B DATASET v1.0 Category: Terminal Based Game ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

typedef struct {
    char name[20];
    int score;
} player_t;

player_t players[5];

void init_players() {
    int i;

    for (i = 0; i < 5; i++) {
        sprintf(players[i].name, "Player %d", i + 1);
        players[i].score = 0;
    }
}

void print_scoreboard() {
    int i;

    printf("Scoreboard:\n");
    for (i = 0; i < 5; i++) {
        printf("Player %d: %d\n", i + 1, players[i].score);
    }
}

void add_score(int score) {
    int i;

    for (i = 0; i < 5; i++) {
        if (players[i].name[0] == '\0') {
            break;
        }
    }

    if (i == 5) {
        printf("No more players can score!\n");
        return;
    }

    players[i].score += score;
    print_scoreboard();
}

void game_loop() {
    int choice;

    printf("Welcome to the Satisfied Game!\n");
    printf("Please enter your name: ");
    fgets(players[0].name, 20, stdin);

    init_players();

    while (1) {
        printf("Here are your options:\n");
        printf("1. Add score\n");
        printf("2. View scoreboard\n");
        printf("3. Quit\n");

        scanf("%d", &choice);

        switch (choice) {
            case 1:
                int score;
                printf("Enter your score: ");
                scanf("%d", &score);
                add_score(score);
                break;

            case 2:
                print_scoreboard();
                break;

            case 3:
                printf("Goodbye! You have satisfied your inner gamer.\n");
                return;
        }
    }
}

int main() {
    srand(time(NULL));

    game_loop();

    return 0;
}