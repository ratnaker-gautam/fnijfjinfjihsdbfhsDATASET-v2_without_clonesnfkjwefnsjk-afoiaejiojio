//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: minimalist
#include <ncurses.h>
#include <unistd.h>

#define FIELD_WIDTH 40
#define FIELD_HEIGHT 20
#define PADDLE_HEIGHT 3
#define PADDLE_WIDTH 1

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
} Paddle;

void draw(Ball *ball, Paddle *player, Paddle *ai) {
    clear();
    mvprintw(ball->y, ball->x, "O");
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        mvprintw(player->y + i, player->x, "|");
        mvprintw(ai->y + i, ai->x, "|");
    }
    refresh();
}

void move_ball(Ball *ball, int *ball_speed_x, int *ball_speed_y) {
    ball->x += *ball_speed_x;
    ball->y += *ball_speed_y;

    // Bounce off top and bottom
    if (ball->y <= 0 || ball->y >= FIELD_HEIGHT - 1) {
        *ball_speed_y *= -1;
    }
}

void check_collision(Ball *ball, Paddle *player, Paddle *ai, int *ball_speed_x) {
    // Player paddle collision
    if (ball->x == player->x + 1 && ball->y >= player->y && ball->y < player->y + PADDLE_HEIGHT) {
        *ball_speed_x *= -1;
    }
    
    // AI paddle collision
    if (ball->x == ai->x && ball->y >= ai->y && ball->y < ai->y + PADDLE_HEIGHT) {
        *ball_speed_x *= -1;
    }

    // Ball out of bounds (reset)
    if (ball->x <= 0 || ball->x >= FIELD_WIDTH - 1) {
        ball->x = FIELD_WIDTH / 2;
        ball->y = FIELD_HEIGHT / 2;
    }
}

void update_ai(Ball *ball, Paddle *ai) {
    // Simple AI to follow the ball
    if (ball->y < ai->y) {
        ai->y--;
    } else if (ball->y > ai->y + PADDLE_HEIGHT - 1) {
        ai->y++;
    }

    // Keep AI paddle within bounds
    if (ai->y < 0) {
        ai->y = 0;
    } else if (ai->y > FIELD_HEIGHT - PADDLE_HEIGHT) {
        ai->y = FIELD_HEIGHT - PADDLE_HEIGHT;
    }
}

int main() {
    initscr();
    noecho();
    cbreak();
    nodelay(stdscr, TRUE);
    keypad(stdscr, TRUE);
    curs_set(FALSE);

    Ball ball = {FIELD_WIDTH / 2, FIELD_HEIGHT / 2};
    Paddle player = {0, FIELD_HEIGHT / 2 - PADDLE_HEIGHT / 2};
    Paddle ai = {FIELD_WIDTH - 1, FIELD_HEIGHT / 2 - PADDLE_HEIGHT / 2};
    
    int ball_speed_x = 1;
    int ball_speed_y = 1;
    int ch;

    while (1) {
        draw(&ball, &player, &ai);
        move_ball(&ball, &ball_speed_x, &ball_speed_y);
        check_collision(&ball, &player, &ai, &ball_speed_x);
        update_ai(&ball, &ai);

        ch = getch();
        if (ch == 'q') break; // Quit on 'q'
        
        // Move player paddle
        if (ch == KEY_UP && player.y > 0) {
            player.y--;
        } else if (ch == KEY_DOWN && player.y < FIELD_HEIGHT - PADDLE_HEIGHT) {
            player.y++;
        }

        usleep(50000); // Control the game speed
    }

    endwin();
    return 0;
}