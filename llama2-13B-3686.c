//LLAMA2-13B DATASET v1.0 Category: Terminal Based Game ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

typedef struct {
    char name[20];
    int score;
} player_t;

player_t players[5];

void init_players(void) {
    int i;
    for (i = 0; i < 5; i++) {
        players[i].name[0] = '\0';
        players[i].score = 0;
    }
}

void add_player(char *name) {
    int i;
    for (i = 0; i < 5; i++) {
        if (strcmp(players[i].name, name) == 0) {
            printf("Player %s already exists. Choose a different name.\n", name);
            return;
        }
    }
    strcpy(players[i].name, name);
    players[i].score = 0;
}

void play_game(void) {
    int i, j;
    char command[20];
    char answer[20];

    for (i = 0; i < 5; i++) {
        printf("Player %d: %s\n", i + 1, players[i].name);
    }

    do {
        printf("Enter a command (q to quit): ");
        fgets(command, 20, stdin);
        command[strcspn(command, "\n")] = 0;

        for (j = 0; j < 5; j++) {
            if (strcmp(command, players[j].name) == 0) {
                printf("You have chosen %s. Here is the answer:\n", players[j].name);
                srand(time(NULL));
                answer[0] = 'A' + (rand() % 26);
                answer[1] = 'B' + (rand() % 26);
                answer[2] = '\0';
                printf("The answer is: %s\n", answer);
                break;
            }
        }
    } while (strcmp(command, "q") != 0);
}

int main(void) {
    init_players();

    while (1) {
        play_game();
    }

    return 0;
}