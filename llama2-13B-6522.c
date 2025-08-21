//LLAMA2-13B DATASET v1.0 Category: Table Game ; Style: retro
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

void init_game(void);
void handle_input(char input);
void update_game(void);
void draw_game(void);

int main(void) {
    init_game();

    while (1) {
        update_game();
        draw_game();
        printf("Press any key to continue...");
        getchar();
    }

    return 0;
}

void init_game(void) {
    int i;

    for (i = 0; i < 5; i++) {
        players[i].name[0] = '\0';
        players[i].score = 0;
    }

    srand(time(NULL));
}

void handle_input(char input) {
    int i;

    for (i = 0; i < 5; i++) {
        if (input == players[i].name[0]) {
            players[i].score++;
            break;
        }
    }
}

void update_game(void) {
    int i;

    for (i = 0; i < 5; i++) {
        if (players[i].score == WIDTH) {
            players[i].name[0] = '*';
            players[i].score = 0;
        }
    }
}

void draw_game(void) {
    int i;
    int j;

    for (i = 0; i < 5; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (i == j / 5) {
                printf(" %c", players[i].name[j % 5]);
            } else {
                printf("   ");
            }
        }
        printf("\n");
    }
}