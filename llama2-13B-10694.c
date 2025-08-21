//LLAMA2-13B DATASET v1.0 Category: Terminal Based Game ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WIN_WIDTH 80
#define WIN_HEIGHT 25

typedef struct {
    char name[20];
    int health;
    int attack;
} player_t;

typedef struct {
    char message[100];
} message_t;

player_t players[5];
message_t messages[5];

void init_players(void);
void handle_input(void);
void update_players(void);
void draw_game(void);
void update_messages(void);
void draw_messages(void);

int main(void) {
    srand(time(NULL));

    init_players();

    while (1) {
        handle_input();
        update_players();
        update_messages();
        draw_game();
        draw_messages();
    }

    return 0;
}

void init_players(void) {
    int i;

    for (i = 0; i < 5; i++) {
        sprintf(players[i].name, "Player %d", i + 1);
        players[i].health = 100;
        players[i].attack = 5;
    }
}

void handle_input(void) {
    int input;

    printf("> ");
    scanf("%d", &input);

    switch (input) {
        case 1:
            players[0].health -= 10;
            break;
        case 2:
            players[1].health -= 10;
            break;
        case 3:
            players[2].health -= 10;
            break;
        case 4:
            players[3].health -= 10;
            break;
        case 5:
            players[4].health -= 10;
            break;
    }
}

void update_players(void) {
    int i;

    for (i = 0; i < 5; i++) {
        if (players[i].health <= 0) {
            strcpy(messages[0].message, "Player ");
            strcat(messages[0].message, players[i].name);
            strcat(messages[0].message, " has died!");
            break;
        }
    }
}

void update_messages(void) {
    int i;

    for (i = 0; i < 5; i++) {
        if (messages[i].message[0] == '\0') {
            messages[i].message[0] = '\0';
        }
    }
}

void draw_game(void) {
    int i;

    for (i = 0; i < 5; i++) {
        printf("%d) %s (%d/%d)\n", i + 1, players[i].name, players[i].health, players[i].attack);
    }
}

void draw_messages(void) {
    int i;

    for (i = 0; i < 5; i++) {
        printf("%d) %s\n", i + 1, messages[i].message);
    }
}