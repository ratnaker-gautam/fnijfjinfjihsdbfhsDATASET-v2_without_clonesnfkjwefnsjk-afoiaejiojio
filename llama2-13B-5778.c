//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/wait.h>
#include <unistd.h>

#define MAX_PLAYERS 4
#define MAX_MSG_LEN 100

struct player {
    char name[20];
    int score;
};

struct game {
    int round;
    char question[100];
    struct player players[MAX_PLAYERS];
};

void init_game(struct game *g) {
    g->round = 0;
    g->question[0] = '\0';
    memset(g->players, 0, sizeof(g->players));
}

void add_player(struct game *g, const char *name) {
    int i;
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (g->players[i].name[0] == '\0') {
            strcpy(g->players[i].name, name);
            g->players[i].score = 0;
            break;
        }
    }
}

void ask_question(struct game *g) {
    char answer[100];
    printf("Round %d: %s\n", g->round, g->question);
    fgets(answer, 100, stdin);
    g->question[0] = '\0';
    if (answer[0] == '\0') {
        g->round++;
        return;
    }
    if (strcmp(answer, "correct") == 0) {
        g->players[0].score++;
    } else {
        g->players[1].score++;
    }
}

void print_score(struct game *g) {
    int i;
    printf("Round %d: ", g->round);
    for (i = 0; i < MAX_PLAYERS; i++) {
        printf("%s: %d\n", g->players[i].name, g->players[i].score);
    }
}

int main(void) {
    struct game g;
    init_game(&g);

    while (1) {
        add_player(&g, "Player 1");
        add_player(&g, "Player 2");
        ask_question(&g);
        print_score(&g);

        // Wait for a player to press enter
        sleep(1);
    }

    return 0;
}