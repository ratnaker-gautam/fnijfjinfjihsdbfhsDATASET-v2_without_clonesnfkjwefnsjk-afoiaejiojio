//LLAMA2-13B DATASET v1.0 Category: Terminal Based Game ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIN_WIDTH 80
#define WIN_HEIGHT 25

typedef struct {
    char name[20];
    int score;
} player_t;

player_t players[5];

void init_players(void);
void print_players(void);
void handle_input(int key);
void update_players(void);
void draw_game(void);

int main(void) {
    init_players();

    while (1) {
        draw_game();
        update_players();
        handle_input(getch());
    }

    return 0;
}

void init_players(void) {
    int i;

    for (i = 0; i < 5; i++) {
        players[i].name[0] = '\0';
        players[i].score = 0;
    }
}

void print_players(void) {
    int i;

    printf("Player List:\n");
    for (i = 0; i < 5; i++) {
        printf("   %-19s %5d\n", players[i].name, players[i].score);
    }
}

void handle_input(int key) {
    int i;

    switch (key) {
        case '1':
            players[0].name[0] = 'A';
            players[0].score++;
            break;
        case '2':
            players[1].name[0] = 'B';
            players[1].score++;
            break;
        case '3':
            players[2].name[0] = 'C';
            players[2].score++;
            break;
        case '4':
            players[3].name[0] = 'D';
            players[3].score++;
            break;
        case '5':
            players[4].name[0] = 'E';
            players[4].score++;
            break;
    }
}

void update_players(void) {
    int i;

    for (i = 0; i < 5; i++) {
        if (players[i].score > 10) {
            players[i].name[0] = 'W';
        }
    }
}

void draw_game(void) {
    int i;
    char pad[20];

    clear();
    printf("Welcome to Gratitude Game!\n");
    printf("Please enter a key to move your player: ");
    printf("A - Up, B - Down, C - Left, D - Right, E - Exit\n");

    for (i = 0; i < 5; i++) {
        printf("%-19s %5d\n", players[i].name, players[i].score);
    }

    for (i = 0; i < WIN_HEIGHT; i++) {
        printf("______%c", pad[i % 20]);
    }

    printf("\n");
}

int getch(void) {
    int c;

    c = getchar();

    if (c == EOF) {
        return EOF;
    }

    return c;
}