//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <ncurses.h>
#include <arpa/inet.h>

#define PORT 8080
#define WIDTH 30
#define HEIGHT 20
#define PADDLE_WIDTH 5
#define BALL_CHAR 'O'
#define PADDLE_CHAR '─'
#define BRICK_CHAR '#'
#define MAX_PLAYERS 2

typedef struct {
    int x, y;
    int dx, dy;
} Ball;

typedef struct {
    int x, y;
} Paddle;

typedef struct {
    char brick[WIDTH][HEIGHT];
    Ball ball;
    Paddle paddles[MAX_PLAYERS];
} GameState;

void initGame(GameState *game) {
    memset(game->brick, ' ', sizeof(game->brick));
    // Set up bricks
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < 4; j++) {
            game->brick[i][j] = BRICK_CHAR;
        }
    }
    game->ball.x = WIDTH / 2;
    game->ball.y = HEIGHT / 2;
    game->ball.dx = 1;
    game->ball.dy = 1;
    
    for (int i = 0; i < MAX_PLAYERS; i++) {
        game->paddles[i].x = (WIDTH / MAX_PLAYERS) * i;
        game->paddles[i].y = HEIGHT - 1;
    }
}

void drawGame(WINDOW *win, GameState *game) {
    werase(win);
    // Draw bricks
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (game->brick[i][j] != ' ') {
                mvwaddch(win, j, i, game->brick[i][j]);
            }
        }
    }
    // Draw ball
    mvwaddch(win, game->ball.y, game->ball.x, BALL_CHAR);
    // Draw paddles
    for (int i = 0; i < MAX_PLAYERS; i++) {
        for (int j = 0; j < PADDLE_WIDTH; j++) {
            mvwaddch(win, game->paddles[i].y, game->paddles[i].x + j, PADDLE_CHAR);
        }
    }
    wrefresh(win);
}

void updateBall(GameState *game) {
    game->ball.x += game->ball.dx;
    game->ball.y += game->ball.dy;
    
    // Bounce off walls
    if (game->ball.x <= 0 || game->ball.x >= WIDTH - 1) {
        game->ball.dx *= -1;
    }
    if (game->ball.y <= 0) {
        game->ball.dy *= -1;
    }
}

int main() {
    int sockfd;
    struct sockaddr_in server_addr, client_addr;
    
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Socket creation error");
        return -1;
    }
    
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);
    
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Binding failed");
        close(sockfd);
        return -1;
    }
    
    if (listen(sockfd, 3) < 0) {
        perror("Listening failed");
        close(sockfd);
        return -1;
    }
    
    printf("Waiting for players to connect...\n");
    
    GameState game;
    initGame(&game);
    
    int new_socket;
    socklen_t addrlen = sizeof(client_addr);
    while ((new_socket = accept(sockfd, (struct sockaddr *)&client_addr, &addrlen))) {
        printf("Player connected!\n");
        initscr();
        noecho();
        cbreak();
        
        WINDOW *win = newwin(HEIGHT, WIDTH, 0, 0);
        keypad(win, TRUE);
        
        while (1) {
            drawGame(win, &game);
            updateBall(&game);

            int ch = wgetch(win);
            if (ch == KEY_LEFT && game.paddles[0].x > 0) {
                game.paddles[0].x--;
            } else if (ch == KEY_RIGHT && game.paddles[0].x < WIDTH - PADDLE_WIDTH) {
                game.paddles[0].x++;
            }
            // Add logic for other player controls or server interactions here
            
            usleep(100000);
        }
        
        delwin(win);
        endwin();
        close(new_socket);
    }

    close(sockfd);
    return 0;
}