//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: retro
#include <ncurses.h>
#include <unistd.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 1
#define BALL_SYMBOL 'O'
#define PADDLE_SYMBOL '|'

typedef struct {
    int x;
    int y;
} Ball;

typedef struct {
    int x;
    int y;
    int score;
} Paddle;

void setup(Paddle *player, Paddle *ai, Ball *ball) {
    player->x = 1;
    player->y = HEIGHT / 2;
    player->score = 0;

    ai->x = WIDTH - 2;
    ai->y = HEIGHT / 2;
    ai->score = 0;

    ball->x = WIDTH / 2;
    ball->y = HEIGHT / 2;
}

void draw(Paddle player, Paddle ai, Ball ball) {
    clear();
    
    // Draw player paddle
    for (int i = 0; i < 3; i++) {
        mvprintw(player.y + i - 1, player.x, "%c", PADDLE_SYMBOL);
    }

    // Draw AI paddle
    for (int i = 0; i < 3; i++) {
        mvprintw(ai.y + i - 1, ai.x, "%c", PADDLE_SYMBOL);
    }
    
    // Draw ball
    mvprintw(ball.y, ball.x, "%c", BALL_SYMBOL);

    // Print scores
    mvprintw(0, (WIDTH / 2) - 5, "Player: %d  AI: %d", player.score, ai.score);
    
    refresh();
}

void input(Paddle *player) {
    int ch = getch();
    
    // Move player's paddle
    if (ch == KEY_UP && player->y > 1) {
        player->y--;
    } else if (ch == KEY_DOWN && player->y < HEIGHT - 3) {
        player->y++;
    }
}

void update_ai(Paddle *ai, Ball ball) {
    if (ball.y < ai->y && ai->y > 1) {
        ai->y--;
    } else if (ball.y > ai->y + 2 && ai->y < HEIGHT - 3) {
        ai->y++;
    }
}

void move_ball(Ball *ball, Paddle player, Paddle ai, int *ball_dx, int *ball_dy) {
    if (ball->y == 0 || ball->y == HEIGHT - 1) {
        *ball_dy = -(*ball_dy);  // Reverse direction on hitting top or bottom
    }
    
    if ((ball->x == player.x + PADDLE_WIDTH && ball->y >= player.y - 1 && ball->y <= player.y + 1) || 
        (ball->x == ai.x - 1 && ball->y >= ai.y - 1 && ball->y <= ai.y + 1)) {
        *ball_dx = -(*ball_dx); // Reverse direction on hitting paddles
    }

    // Move ball
    ball->x += *ball_dx;
    ball->y += *ball_dy;

    // Check for scoring
    if (ball->x < 0) {
        ai.score++;
        ball->x = WIDTH / 2;
        ball->y = HEIGHT / 2;
    } else if (ball->x >= WIDTH) {
        player.score++;
        ball->x = WIDTH / 2;
        ball->y = HEIGHT / 2;
    }
}

int main() {
    Paddle player, ai;
    Ball ball;
    int ball_dx = 1, ball_dy = 1;

    initscr(); 
    cbreak(); 
    noecho(); 
    curs_set(0);
    keypad(stdscr, TRUE);
    timeout(100); // Non-blocking input
    setup(&player, &ai, &ball);

    while (1) {
        input(&player);
        update_ai(&ai, ball);
        move_ball(&ball, player, ai, &ball_dx, &ball_dy);
        draw(player, ai, ball);
        
        // Small delay to control ball speed
        usleep(70000);
    }

    endwin();
    return 0;
}