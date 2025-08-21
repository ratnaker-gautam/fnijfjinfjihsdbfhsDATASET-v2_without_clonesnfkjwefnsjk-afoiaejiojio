//LLAMA2-13B DATASET v1.0 Category: Table Game ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIN_WIDTH 800
#define WIN_HEIGHT 600

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    char name[50];
    int score;
} Player;

typedef struct {
    Position position;
    char name[50];
    int score;
} Table;

Table tables[5];
Player players[5];

void init_tables(void);
void init_players(void);
void handle_events(void);
void update_tables(void);
void render_tables(void);

int main(void) {
    init_tables();
    init_players();

    while (1) {
        handle_events();
        update_tables();
        render_tables();
    }

    return 0;
}

void init_tables(void) {
    int i;

    for (i = 0; i < 5; i++) {
        tables[i].position.x = (rand() % WIN_WIDTH) - 400;
        tables[i].position.y = (rand() % WIN_HEIGHT) - 300;
        tables[i].name[0] = '\0';
        tables[i].score = 0;
    }
}

void init_players(void) {
    int i;

    for (i = 0; i < 5; i++) {
        players[i].name[0] = '\0';
        players[i].score = 0;
    }
}

void handle_events(void) {
    int i;

    for (i = 0; i < 5; i++) {
        if (getch() == 'a' || getch() == 'A') {
            tables[i].position.x += 20;
        } else if (getch() == 'd' || getch() == 'D') {
            tables[i].position.x -= 20;
        } else if (getch() == 'w' || getch() == 'W') {
            tables[i].position.y += 20;
        } else if (getch() == 's' || getch() == 'S') {
            tables[i].position.y -= 20;
        }

        if (tables[i].position.x < 0 || tables[i].position.x >= WIN_WIDTH
                || tables[i].position.y < 0 || tables[i].position.y >= WIN_HEIGHT) {
            tables[i].position.x = (rand() % WIN_WIDTH) - 400;
            tables[i].position.y = (rand() % WIN_HEIGHT) - 300;
        }
    }
}

void update_tables(void) {
    int i;

    for (i = 0; i < 5; i++) {
        tables[i].score += tables[i].position.x + tables[i].position.y;
    }
}

void render_tables(void) {
    int i;
    char temp[50];

    for (i = 0; i < 5; i++) {
        printf("%s: %d", tables[i].name, tables[i].score);
        if (i < 4) {
            printf(" %c", 'a' + (i % 2));
        }
        printf("\n");

        if (tables[i].position.x > 0 && tables[i].position.x < WIN_WIDTH
                && tables[i].position.y > 0 && tables[i].position.y < WIN_HEIGHT) {
            printf("  [%d, %d]", tables[i].position.x, tables[i].position.y);
        }
    }
}