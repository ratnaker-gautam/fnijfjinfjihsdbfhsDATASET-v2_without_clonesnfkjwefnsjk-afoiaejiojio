//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>
#include <stdbool.h>

#define ROWS 10
#define COLS 20

typedef struct
{
    int x;
    int y;
    int velocity_x;
    int velocity_y;
} Ball;

typedef struct
{
    int x;
    int y;
    int score;
} Paddle;

typedef struct
{
    Paddle paddle1;
    Paddle paddle2;
    Ball ball;
} Game;

Game createGame()
{
    Game game;
    game.paddle1.x = 0;
    game.paddle1.y = 0;
    game.paddle2.x = COLS - 1;
    game.paddle2.y = 0;
    game.ball.x = (COLS - 1) / 2;
    game.ball.y = (ROWS - 1) / 2;
    game.ball.velocity_x = 1;
    game.ball.velocity_y = 1;
    return game;
}

void drawBoard(Game game)
{
    printf("\n");
    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            if (i == 0 || i == ROWS - 1 || j == 0 || j == COLS - 1)
                printf("###");
            else
                printf(" ");
        }
        printf("\n");
    }
    printf("\n");
}

void movePaddle(Game game, int key)
{
    if (key == 'w')
    {
        game.paddle2.y -= 1;
    }
    else if (key =='s')
    {
        game.paddle2.y += 1;
    }
    else if (key == 'a')
    {
        game.paddle2.x -= 1;
    }
    else if (key == 'd')
    {
        game.paddle2.x += 1;
    }
}

void moveBall(Game game)
{
    game.ball.x += game.ball.velocity_x;
    game.ball.y += game.ball.velocity_y;
    if (game.ball.x < 0 || game.ball.x >= COLS)
    {
        game.ball.velocity_x *= -1;
    }
    if (game.ball.y < 0 || game.ball.y >= ROWS)
    {
        game.ball.velocity_y *= -1;
    }
    if (game.ball.x == 0)
    {
        game.paddle1.score += 1;
    }
    else if (game.ball.x == COLS - 1)
    {
        game.paddle2.score += 1;
    }
}

void aiMovePaddle(Game game)
{
    if (game.ball.y == 0)
    {
        if (game.ball.x > game.paddle2.x)
        {
            game.paddle2.x -= 1;
        }
        else
        {
            game.paddle2.x += 1;
        }
    }
    else if (game.ball.y == ROWS - 1)
    {
        if (game.ball.x > game.paddle2.x)
        {
            game.paddle2.x += 1;
        }
        else
        {
            game.paddle2.x -= 1;
        }
    }
}

void playGame(Game game)
{
    int key = 0;
    int score1 = 0;
    int score2 = 0;
    while (true)
    {
        drawBoard(game);
        printf("Player: %d AI: %d\n", game.paddle1.score, game.paddle2.score);
        movePaddle(game, key);
        moveBall(game);
        aiMovePaddle(game);
        key = getchar();
        if (game.paddle1.score == 5 || game.paddle2.score == 5)
        {
            printf("%s wins!\n", (game.paddle1.score == 5)? "Player" : "AI");
            break;
        }
    }
}

int main()
{
    srand(time(NULL));
    Game game = createGame();
    playGame(game);
    return 0;
}