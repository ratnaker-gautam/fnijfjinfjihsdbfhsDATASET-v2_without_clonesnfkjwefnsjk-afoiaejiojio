//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: energetic
#include <ncurses.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 4
#define BALL_SPEED 1
#define AI_SPEED 1

typedef struct {
    int x, y; // Ball position
    int dx, dy; // Ball direction
} Ball;

typedef struct {
    int x, y; // Paddle position
} Paddle;

void initialize_game(Ball *ball, Paddle *player, Paddle *ai) {
    ball->x = WIDTH / 2; 
    ball->y = HEIGHT / 2; 
    ball->dx = BALL_SPEED; 
    ball->dy = BALL_SPEED;
    
    player->x = 1; 
    player->y = (HEIGHT - PADDLE_HEIGHT) / 2;
    
    ai->x = WIDTH - 2; 
    ai->y = (HEIGHT - PADDLE_HEIGHT) / 2;
}

void draw_ball(Ball *ball) {
    mvprintw(ball->y, ball->x, "O");
}

void draw_paddle(Paddle *paddle) {
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        mvprintw(paddle->y + i, paddle->x, "|");
    }
}

void clear_ball(Ball *ball) {
    mvprintw(ball->y, ball->x, " ");
}

void clear_paddle(Paddle *paddle) {
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        mvprintw(paddle->y + i, paddle->x, " ");
    }
}

void move_ball(Ball *ball) {
    ball->x += ball->dx;
    ball->y += ball->dy;

    if (ball->y <= 0 || ball->y >= HEIGHT - 1) { 
        ball->dy = -ball->dy;
    }
}

void ai_move(Ball *ball, Paddle *ai) {
    if (ball->y < ai->y) {
        ai->y -= AI_SPEED;
    } else if (ball->y > ai->y + PADDLE_HEIGHT - 1) {
        ai->y += AI_SPEED;
    }

    if (ai->y < 0) ai->y = 0;
    if (ai->y > HEIGHT - PADDLE_HEIGHT) ai->y = HEIGHT - PADDLE_HEIGHT;
}

int check_collision(Ball *ball, Paddle *paddle) {
    if (ball->x == paddle->x) {
        if (ball->y >= paddle->y && ball->y < paddle->y + PADDLE_HEIGHT) {
            ball->dx = -ball->dx; // Change direction on hit
            return 1;
        }
    }
    return 0;
}

int main() {
    Ball ball;
    Paddle player, ai;

    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(FALSE);
    timeout(100); // Non-blocking input timeout
    
    initialize_game(&ball, &player, &ai);

    while (1) {
        clear();
        draw_ball(&ball);
        draw_paddle(&player);
        draw_paddle(&ai);
        refresh();

        int ch = getch();
        switch (ch) {
            case KEY_UP:
                if (player.y > 0) player.y--;
                break;
            case KEY_DOWN:
                if (player.y < HEIGHT - PADDLE_HEIGHT) player.y++;
                break;
            case 'q':
                endwin();
                exit(0);
                break;
        }

        clear_ball(&ball);
        clear_paddle(&ai);

        move_ball(&ball);
        ai_move(&ball, &ai);
        
        check_collision(&ball, &player);
        check_collision(&ball, &ai);
        
        if (ball.x < 0 || ball.x > WIDTH - 1) {
            ball.x = WIDTH / 2;
            ball.y = HEIGHT / 2; // Reset ball position
        }

        usleep(70000); // Control game speed
    }

    endwin();
    return 0;
}