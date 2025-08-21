//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: Dennis Ritchie
#include <strings.h>
#include <stdlib.h>
#include <time.h>
#include <stdio.h>

#define MAX 6

struct game {
    char board[MAX][MAX];
    int x;
    int y;
    int turn;
    int count;
};

void init(struct game *g) {
    int i, j;
    for (i = 0; i < MAX; i++) {
        for (j = 0; j < MAX; j++) {
            g->board[i][j] = ' ';
        }
    }
    g->x = MAX / 2;
    g->y = MAX / 2;
    g->turn = 0;
    g->count = 0;
}

void draw(struct game *g) {
    int i, j;
    for (i = 0; i < MAX; i++) {
        for (j = 0; j < MAX; j++) {
            printf("%c ", g->board[i][j]);
        }
        printf("\n");
    }
}

void move(struct game *g, int dx, int dy) {
    int nx = g->x + dx;
    int ny = g->y + dy;
    if (nx >= 0 && nx < MAX && ny >= 0 && ny < MAX && g->board[ny][nx] == ' ') {
        g->board[g->y][g->x] = ' ';
        g->x = nx;
        g->y = ny;
        g->board[g->y][g->x] = g->turn == 0 ? 'X' : 'O';
    }
}

int check(struct game *g, int x, int y) {
    int i, j;
    for (i = -1; i <= 1; i++) {
        for (j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) {
                continue;
            }
            int nx = x + i;
            int ny = y + j;
            int count = 0;
            while (nx >= 0 && nx < MAX && ny >= 0 && ny < MAX && g->board[ny][nx] == g->board[y][x]) {
                count++;
                nx += i;
                ny += j;
            }
            if (count >= 5) {
                return 1;
            }
        }
    }
    return 0;
}

int main() {
    struct game g;
    init(&g);
    draw(&g);
    while (1) {
        int dx, dy;
        if (g.turn == 0) {
            printf("X's turn (WASD): ");
            scanf("%c", &dx);
            scanf("%c", &dy);
            getchar();
        } else {
            srand(time(NULL));
            dx = rand() % 3 - 1;
            dy = rand() % 3 - 1;
        }
        move(&g, dx, dy);
        if (check(&g, g.x, g.y)) {
            draw(&g);
            printf("%s wins!\n", g.turn == 0 ? "X" : "O");
            break;
        }
        g.turn = !g.turn;
        g.count++;
        if (g.count == MAX * MAX) {
            draw(&g);
            printf("Draw!\n");
            break;
        }
        draw(&g);
    }
    return 0;
}