//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: high level of detail
#include <ncurses.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40
#define PADDLE_HEIGHT 4
#define PADDLE_WIDTH 1
#define BALL_SIZE 1

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position pos;
    int score;
} Player;

void initialize_game(Player *player, Player *ai, Position *ball);
void draw_game(Player *player, Player *ai, Position *ball);
void move_ball(Position *ball, int *dx, int *dy, Player *player, Player *ai);
void move_ai(Player *ai, Position *ball);
int check_collision(Position *ball, Player *player, Player *ai);
void update_score(Player *player, Player *ai, Position *ball);

int main() {
    srand(time(NULL));
    initscr();
    noecho();
    cbreak();
    keypad(stdscr, TRUE);
    timeout(100);

    Player player = {{1, HEIGHT / 2 - PADDLE_HEIGHT / 2}, 0};
    Player ai = { {WIDTH - 2, HEIGHT / 2 - PADDLE_HEIGHT / 2}, 0 };
    Position ball = {WIDTH / 2, HEIGHT / 2};
    int dx = 1, dy = 1; // Ball movement direction

    initialize_game(&player, &ai, &ball);

    while (1) {
        int ch = getch();
        if (ch == 'q') break;

        // Move player paddle
        if (ch == KEY_UP && player.pos.y > 1) player.pos.y--;
        if (ch == KEY_DOWN && player.pos.y + PADDLE_HEIGHT < HEIGHT) player.pos.y++;

        move_ai(&ai, &ball);
        move_ball(&ball, &dx, &dy, &player, &ai);
        
        draw_game(&player, &ai, &ball);
    }

    endwin();
    return 0;
}

void initialize_game(Player *player, Player *ai, Position *ball) {
    player->pos.y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
    player->score = 0;
    ai->pos.y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
    ai->score = 0;
    ball->x = WIDTH / 2;
    ball->y = HEIGHT / 2;
}

void draw_game(Player *player, Player *ai, Position *ball) {
    clear();
    // Draw paddles
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        mvaddch(player->pos.y + i, player->pos.x, '|');
        mvaddch(ai->pos.y + i, ai->pos.x, '|');
    }
    // Draw ball
    mvaddch(ball->y, ball->x, 'O');

    // Draw scores
    mvprintw(0, 2, "Player: %d", player->score);
    mvprintw(0, WIDTH - 10, "AI: %d", ai->score);
    
    refresh();
}

void move_ball(Position *ball, int *dx, int *dy, Player *player, Player *ai) {
    ball->x += *dx;
    ball->y += *dy;

    // Check for wall collisions
    if (ball->y <= 0 || ball->y >= HEIGHT - 1) {
        *dy = -(*dy);
    }
    
    // Check for paddle collisions
    if (check_collision(ball, player, ai)) {
        *dx = -(*dx);
        update_score(player, ai, ball);
    }

    // Check if ball goes out of bounds
    if (ball->x < 0) {
        ai->score++;
        ball->x = WIDTH / 2;
        ball->y = HEIGHT / 2;
    } else if (ball->x >= WIDTH) {
        player->score++;
        ball->x = WIDTH / 2;
        ball->y = HEIGHT / 2;
    }
}

void move_ai(Player *ai, Position *ball) {
    // Simple AI to follow the ball
    if (ball->y < ai->pos.y) 
        ai->pos.y--;
    else if (ball->y > ai->pos.y + PADDLE_HEIGHT - 1) 
        ai->pos.y++;
}

int check_collision(Position *ball, Player *player, Player *ai) {
    // Check collision with player paddle
    if (ball->x == player->pos.x + PADDLE_WIDTH - 1 && 
        ball->y >= player->pos.y && ball->y < player->pos.y + PADDLE_HEIGHT) {
        return 1;
    }
    
    // Check Collison with AI paddle
    if (ball->x == ai->pos.x && 
        ball->y >= ai->pos.y && ball->y < ai->pos.y + PADDLE_HEIGHT) {
        return 1;
    }

    return 0;
}

void update_score(Player *player, Player *ai, Position *ball) {
    // Reset the ball position after scoring
    ball->x = WIDTH / 2;
    ball->y = HEIGHT / 2;
}