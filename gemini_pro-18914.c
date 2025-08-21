//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 8
#define NUM_PIECES 12

typedef struct {
    int x;
    int y;
} position;

typedef struct {
    position pos;
    int is_king;
} piece;

typedef struct {
    piece pieces[NUM_PIECES];
    int turn;
} game;

void print_board(game* g) {
    for (int y = 0; y < BOARD_SIZE; y++) {
        for (int x = 0; x < BOARD_SIZE; x++) {
            if ((x + y) % 2 == 0) {
                printf("  ");
            } else {
                piece* p = &g->pieces[y * BOARD_SIZE + x];
                if (p->pos.x == -1 && p->pos.y == -1) {
                    printf("  ");
                } else if (p->is_king) {
                    printf("K ");
                } else {
                    printf("P ");
                }
            }
        }
        printf("\n");
    }
}

int is_valid_move(game* g, int from_x, int from_y, int to_x, int to_y) {
    piece* p = &g->pieces[from_y * BOARD_SIZE + from_x];
    if (p->pos.x == -1 && p->pos.y == -1) {
        return 0;
    }
    if (g->turn != p->is_king ? 1 : 0) {
        return 0;
    }
    if (abs(to_x - from_x) != abs(to_y - from_y)) {
        return 0;
    }
    if (abs(to_x - from_x) != 1 && abs(to_x - from_x) != 2) {
        return 0;
    }
    if (to_x < 0 || to_x >= BOARD_SIZE) {
        return 0;
    }
    if (to_y < 0 || to_y >= BOARD_SIZE) {
        return 0;
    }
    piece* t = &g->pieces[to_y * BOARD_SIZE + to_x];
    if (t->pos.x != -1 && t->pos.y != -1) {
        if (t->is_king == p->is_king) {
            return 0;
        }
        if (abs(to_x - from_x) != 2) {
            return 0;
        }
    }
    return 1;
}

void make_move(game* g, int from_x, int from_y, int to_x, int to_y) {
    piece* p = &g->pieces[from_y * BOARD_SIZE + from_x];
    piece* t = &g->pieces[to_y * BOARD_SIZE + to_x];
    p->pos.x = to_x;
    p->pos.y = to_y;
    if (t->pos.x != -1 && t->pos.y != -1) {
        t->pos.x = -1;
        t->pos.y = -1;
    }
    if (to_y == 0 || to_y == BOARD_SIZE - 1) {
        p->is_king = 1;
    }
    g->turn = !g->turn;
}

int is_game_over(game* g) {
    int num_black = 0;
    int num_white = 0;
    for (int i = 0; i < NUM_PIECES; i++) {
        piece* p = &g->pieces[i];
        if (p->pos.x != -1 && p->pos.y != -1) {
            if (p->is_king) {
                num_black += 1;
            } else {
                num_white += 1;
            }
        }
    }
    return num_black == 0 || num_white == 0;
}

int main() {
    game g;
    for (int i = 0; i < NUM_PIECES; i++) {
        g.pieces[i].pos.x = -1;
        g.pieces[i].pos.y = -1;
    }
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = i % 2; j < BOARD_SIZE; j += 2) {
            g.pieces[i * BOARD_SIZE + j].pos.x = j;
            g.pieces[i * BOARD_SIZE + j].pos.y = i;
            g.pieces[i * BOARD_SIZE + j].is_king = 0;
        }
    }
    for (int i = BOARD_SIZE - 1; i >= 0; i--) {
        for (int j = (i + 1) % 2; j < BOARD_SIZE; j += 2) {
            g.pieces[i * BOARD_SIZE + j].pos.x = j;
            g.pieces[i * BOARD_SIZE + j].pos.y = i;
            g.pieces[i * BOARD_SIZE + j].is_king = 1;
        }
    }
    g.turn = 0;
    srand(time(NULL));
    while (!is_game_over(&g)) {
        int from_x, from_y, to_x, to_y;
        do {
            printf("Your turn:\n");
            print_board(&g);
            printf("Enter the coordinates of the piece you want to move (x, y): ");
            scanf("%d %d", &from_x, &from_y);
            printf("Enter the coordinates of the square you want to move to (x, y): ");
            scanf("%d %d", &to_x, &to_y);
        } while (!is_valid_move(&g, from_x, from_y, to_x, to_y));
        make_move(&g, from_x, from_y, to_x, to_y);
        if (is_game_over(&g)) {
            break;
        }
        do {
            from_x = rand() % BOARD_SIZE;
            from_y = rand() % BOARD_SIZE;
            to_x = rand() % BOARD_SIZE;
            to_y = rand() % BOARD_SIZE;
        } while (!is_valid_move(&g, from_x, from_y, to_x, to_y));
        make_move(&g, from_x, from_y, to_x, to_y);
    }
    print_board(&g);
    if (g.turn) {
        printf("Black wins!\n");
    } else {
        printf("White wins!\n");
    }
    return 0;
}