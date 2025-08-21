//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 30
#define HEIGHT 15
#define PADDLE_HEIGHT 3
#define PADDLE_WIDTH 1
#define BALL_SYMBOL 'O'
#define PADDLE_SYMBOL '|'
#define EMPTY_SYMBOL ' '

struct Paddle {
    int x, y;
};

struct Ball {
    int x, y;
    int dirX, dirY;
};

struct Game {
    struct Paddle player;
    struct Paddle ai;
    struct Ball ball;
};

// Function to initialize the game
void initGame(struct Game* game) {
    game->player.x = 1;
    game->player.y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
    
    game->ai.x = WIDTH - 2;
    game->ai.y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
    
    game->ball.x = WIDTH / 2;
    game->ball.y = HEIGHT / 2;
    game->ball.dirX = 1;
    game->ball.dirY = 1;
}

// Function to draw the game
void drawGame(struct Game* game) {
    system("clear");  // Clear the screen.
    char field[HEIGHT][WIDTH];

    // Create empty field
    for (int y = 0; y < HEIGHT; y++)
        for (int x = 0; x < WIDTH; x++)
            field[y][x] = EMPTY_SYMBOL;

    // Draw Paddles and Ball
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        if (game->player.y + i < HEIGHT)
            field[game->player.y + i][game->player.x] = PADDLE_SYMBOL;
        if (game->ai.y + i < HEIGHT)
            field[game->ai.y + i][game->ai.x] = PADDLE_SYMBOL;
    }
    field[game->ball.y][game->ball.x] = BALL_SYMBOL;

    // Print the field
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++)
            putchar(field[y][x]);
        putchar('\n');
    }
}

// Function to read a character
char getch() {
    struct termios oldt, newt;
    char ch;
    
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    
    return ch;
}

// Function to update the ball's position
void updateBall(struct Game* game) {
    game->ball.x += game->ball.dirX;
    game->ball.y += game->ball.dirY;

    // Collide with top and bottom walls
    if (game->ball.y <= 0 || game->ball.y >= HEIGHT - 1)
        game->ball.dirY *= -1;

    // Collide with paddles
    if (game->ball.x == game->player.x && game->ball.y >= game->player.y && game->ball.y < game->player.y + PADDLE_HEIGHT)
        game->ball.dirX *= -1;

    if (game->ball.x == game->ai.x && game->ball.y >= game->ai.y && game->ball.y < game->ai.y + PADDLE_HEIGHT)
        game->ball.dirX *= -1;

    // Reset ball if it goes out of bounds
    if (game->ball.x < 0 || game->ball.x >= WIDTH) {
        game->ball.x = WIDTH / 2;
        game->ball.y = HEIGHT / 2;
        game->ball.dirX *= -1;  // Change direction
    }
}

// Function to update AI's position
void updateAI(struct Game* game) {
    if (game->ball.y < game->ai.y)
        game->ai.y--;
    else if (game->ball.y > game->ai.y + PADDLE_HEIGHT - 1)
        game->ai.y++;
    
    // Keep AI within bounds
    if (game->ai.y < 0)
        game->ai.y = 0;
    else if (game->ai.y > HEIGHT - PADDLE_HEIGHT)
        game->ai.y = HEIGHT - PADDLE_HEIGHT;
}

// Create a romantic loop of the game
int main() {
    struct Game game;
    initGame(&game);

    while (1) {
        drawGame(&game);  // Paint falling in love
        updateBall(&game);  // A dance with fate
        updateAI(&game);  // AI, the rival in this grand ball

        // Handle player input
        if (kbhit()) {
            char ch = getch();
            if (ch == 'w' && game.player.y > 0) // Move up
                game.player.y--;
            else if (ch == 's' && game.player.y < HEIGHT - PADDLE_HEIGHT) // Move down
                game.player.y++;
            else if (ch == 'q') // Quit game
                break;
        }
        usleep(100000); // Slow down the game loop
    }

    return 0;
}

// Function that detects if a key was pressed
int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    char ch;
    int count;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    count = read(STDIN_FILENO, &ch, 1);
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    
    if (count >= 1) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}