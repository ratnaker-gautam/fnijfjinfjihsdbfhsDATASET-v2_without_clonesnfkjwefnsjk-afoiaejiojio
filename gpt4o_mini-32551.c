//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>

#define WIDTH 40
#define HEIGHT 20

int ball_x, ball_y, paddle1_y, paddle2_y, score1, score2, ball_dir_x, ball_dir_y;

void setup() {
    ball_x = WIDTH / 2;
    ball_y = HEIGHT / 2;
    paddle1_y = HEIGHT / 2 - 2;
    paddle2_y = HEIGHT / 2 - 2;
    score1 = 0;
    score2 = 0;
    ball_dir_x = 1;
    ball_dir_y = 1;
}

void draw() {
    clear();
    
    mvprintw(0, WIDTH / 2 - 4, "PONG!");
    mvprintw(1, 2, "Player 1: %d", score1);
    mvprintw(1, WIDTH - 15, "Player 2: %d", score2);

    for (int i = 0; i < HEIGHT; i++) {
        mvprintw(i + 2, 0, "|");
        mvprintw(i + 2, WIDTH - 1, "|");
    }

    for (int i = 0; i < 4; i++) {
        mvprintw(paddle1_y + i, 1, "#");
        mvprintw(paddle2_y + i, WIDTH - 2, "#");
    }

    mvprintw(ball_y + 2, ball_x, "O");

    refresh();
}

void input() {
    timeout(100);
    int ch = getch();
    switch (ch) {
        case 'w':
            if (paddle1_y > 0) paddle1_y--;
            break;
        case 's':
            if (paddle1_y < HEIGHT - 4) paddle1_y++;
            break;
        case 'q':
            exit(0);
            break;
    }
}

void ai_move() {
    if (ball_y > paddle2_y + 2) {
        if (paddle2_y < HEIGHT - 4) paddle2_y++;
    } else if (ball_y < paddle2_y) {
        if (paddle2_y > 0) paddle2_y--;
    }
}

void logic() {
    ball_x += ball_dir_x;
    ball_y += ball_dir_y;

    if (ball_y <= 0 || ball_y >= HEIGHT - 1) {
        ball_dir_y *= -1;
    }

    if (ball_x == 0) {
        score2++;
        setup();
    }
    if (ball_x == WIDTH - 1) {
        score1++;
        setup();
    }

    if (ball_x == 2 && ball_y >= paddle1_y && ball_y < paddle1_y + 4) {
        ball_dir_x *= -1;
    }
    if (ball_x == WIDTH - 3 && ball_y >= paddle2_y && ball_y < paddle2_y + 4) {
        ball_dir_x *= -1;
    }
}

int main() {
    initscr();
    noecho();
    cbreak();
    setup();

    while (1) {
        draw();
        input();
        ai_move();
        logic();
        usleep(50000);  // Sleep for a while to control game speed
    }

    endwin();
    return 0;
}