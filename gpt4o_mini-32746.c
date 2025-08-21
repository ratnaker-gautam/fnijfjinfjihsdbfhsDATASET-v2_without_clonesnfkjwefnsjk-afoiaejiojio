//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 3
#define BALL_SYMBOL '⚽'
#define PADDLE_SYMBOL '█'
#define LEFT_PADDLE_X 1
#define RIGHT_PADDLE_X (WIDTH - 2)

typedef struct {
    int x;
    int y;
    int dx;
    int dy;
} Ball;

typedef struct {
    int y;
    int score;
} Paddle;

void initialize_game(WINDOW *win);
void draw_border(WINDOW *win);
void update_ball(Ball *ball, Paddle *player, Paddle *ai);
void move_paddle(Paddle *paddle, int direction);
void draw_game(WINDOW *win, Ball *ball, Paddle *player, Paddle *ai);
void draw_paddle(WINDOW *win, Paddle *paddle, int x);
void get_ai_move(Ball *ball, Paddle *ai);
void display_score(WINDOW *win, Paddle *player, Paddle *ai);

int main() {
    initscr();
    noecho();
    cbreak();
    curs_set(0);
    keypad(stdscr, TRUE);
    timeout(100);

    WINDOW *win = newwin(HEIGHT + 2, WIDTH + 2, 0, 0);
    Ball ball = {WIDTH / 2, HEIGHT / 2, 1, 1};
    Paddle player = {HEIGHT / 2 - 1, 0};
    Paddle ai = {HEIGHT / 2 - 1, 0};

    initialize_game(win);

    while (1) {
        int input = getch();

        if (input == 'q') break; // Quit the game
        else if (input == KEY_UP) move_paddle(&player, -1);
        else if (input == KEY_DOWN) move_paddle(&player, 1);

        get_ai_move(&ball, &ai);
        update_ball(&ball, &player, &ai);
        draw_game(win, &ball, &player, &ai);
    }

    endwin();
    return 0;
}

void initialize_game(WINDOW *win) {
    draw_border(win);
}

void draw_border(WINDOW *win) {
    box(win, 0, 0);
    wrefresh(win);
}

void update_ball(Ball *ball, Paddle *player, Paddle *ai) {
    ball->x += ball->dx;
    ball->y += ball->dy;

    // Bounce off top and bottom walls
    if (ball->y <= 1 || ball->y >= HEIGHT) {
        ball->dy *= -1;
    }

    // Paddle collision
    if (ball->x == LEFT_PADDLE_X + 1 && ball->y >= player->y && ball->y < player->y + PADDLE_HEIGHT) {
        ball->dx *= -1;
    }
    if (ball->x == RIGHT_PADDLE_X - 1 && ball->y >= ai->y && ball->y < ai->y + PADDLE_HEIGHT) {
        ball->dx *= -1;
    }

    // Scoring
    if (ball->x < 1) {
        ball->x = WIDTH / 2;
        ball->y = HEIGHT / 2;
        ai->score++;
    } 
    if (ball->x > WIDTH) {
        ball->x = WIDTH / 2;
        ball->y = HEIGHT / 2;
        player->score++;
    }
}

void move_paddle(Paddle *paddle, int direction) {
    if (paddle->y + direction >= 1 && paddle->y + PADDLE_HEIGHT + direction <= HEIGHT) {
        paddle->y += direction;
    }
}

void get_ai_move(Ball *ball, Paddle *ai) {
    if (ball->y < ai->y) {
        move_paddle(ai, -1);
    } else if (ball->y > ai->y + PADDLE_HEIGHT - 1) {
        move_paddle(ai, 1);
    }
}

void draw_game(WINDOW *win, Ball *ball, Paddle *player, Paddle *ai) {
    draw_border(win);
    
    mvwaddch(win, ball->y, ball->x, BALL_SYMBOL);
    draw_paddle(win, player, LEFT_PADDLE_X);
    draw_paddle(win, ai, RIGHT_PADDLE_X);
    
    display_score(win, player, ai);
    wrefresh(win);
}

void draw_paddle(WINDOW *win, Paddle *paddle, int x) {
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        mvwaddch(win, paddle->y + i, x, PADDLE_SYMBOL);
    }
}

void display_score(WINDOW *win, Paddle *player, Paddle *ai) {
    mvwprintw(win, 0, 2, "Player Score: %d", player->score);
    mvwprintw(win, 0, WIDTH - 15, "AI Score: %d", ai->score);
}