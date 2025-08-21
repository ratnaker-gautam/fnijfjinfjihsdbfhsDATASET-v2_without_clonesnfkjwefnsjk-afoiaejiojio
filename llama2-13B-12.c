//LLAMA2-13B DATASET v1.0 Category: Terminal Based Game ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

struct game_state {
    int screen[HEIGHT][WIDTH];
    int cursor_x, cursor_y;
    int score;
};

struct game_state init_game_state(void) {
    struct game_state s;
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            s.screen[i][j] = '.';
        }
    }
    s.cursor_x = 0;
    s.cursor_y = 0;
    s.score = 0;
    return s;
}

void draw_screen(struct game_state *s) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", s->screen[i][j]);
        }
        printf("\n");
    }
}

void handle_input(struct game_state *s, char input) {
    switch (input) {
        case 'U':
            s->cursor_y--;
            break;
        case 'D':
            s->cursor_y++;
            break;
        case 'L':
            s->cursor_x--;
            break;
        case 'R':
            s->cursor_x++;
            break;
        case 'S':
            s->score++;
            break;
    }
    s->screen[s->cursor_y][s->cursor_x] = input;
}

void game_loop(struct game_state *s) {
    for (int i = 0; i < 10; i++) {
        handle_input(s, getchar());
        draw_screen(s);
    }
}

int main(void) {
    struct game_state s = init_game_state();
    game_loop(&s);
    return 0;
}