//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define BOARD_SIZE 15
#define SNAKE_SIZE 3

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point *body;
    int size;
} Snake;

typedef struct {
    Point pos;
    int value;
} Food;

typedef enum {
    UP,
    DOWN,
    LEFT,
    RIGHT
} Direction;

void initBoard(char board[][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = ' ';
        }
    }
}

void printBoard(char board[][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c", board[i][j]);
        }
        printf("\n");
    }
}

void initSnake(Snake *snake) {
    snake->body = malloc(sizeof(Point) * SNAKE_SIZE);
    snake->body[0].x = BOARD_SIZE / 2;
    snake->body[0].y = BOARD_SIZE / 2;
    for (int i = 1; i < SNAKE_SIZE; i++) {
        snake->body[i].x = snake->body[i - 1].x - 1;
        snake->body[i].y = snake->body[i - 1].y;
    }
    snake->size = SNAKE_SIZE;
}

void moveSnake(Snake *snake, Direction direction) {
    Point newHead;
    switch (direction) {
        case UP:
            newHead.x = snake->body[0].x - 1;
            newHead.y = snake->body[0].y;
            break;
        case DOWN:
            newHead.x = snake->body[0].x + 1;
            newHead.y = snake->body[0].y;
            break;
        case LEFT:
            newHead.x = snake->body[0].x;
            newHead.y = snake->body[0].y - 1;
            break;
        case RIGHT:
            newHead.x = snake->body[0].x;
            newHead.y = snake->body[0].y + 1;
            break;
    }

    for (int i = snake->size - 1; i > 0; i--) {
        snake->body[i] = snake->body[i - 1];
    }
    snake->body[0] = newHead;
}

void initFood(Food *food) {
    srand(time(NULL));
    food->pos.x = rand() % BOARD_SIZE;
    food->pos.y = rand() % BOARD_SIZE;
    food->value = 1;
}

int checkCollision(Snake *snake, Food *food) {
    if (snake->body[0].x == food->pos.x && snake->body[0].y == food->pos.y) {
        return 1;
    }
    return 0;
}

int main() {
    char board[BOARD_SIZE][BOARD_SIZE];
    Snake snake;
    Food food;
    int direction = RIGHT;
    int running = 1;

    initBoard(board);
    initSnake(&snake);
    initFood(&food);

    while (running) {
        // Handle input
        char input;
        if (scanf(" %c", &input) == 1) {
            switch (input) {
                case 'w':
                    direction = UP;
                    break;
                case 's':
                    direction = DOWN;
                    break;
                case 'a':
                    direction = LEFT;
                    break;
                case 'd':
                    direction = RIGHT;
                    break;
                case 'q':
                    running = 0;
                    break;
            }
        }

        // Move the snake
        moveSnake(&snake, direction);

        // Check for collisions
        if (snake.body[0].x < 0 || snake.body[0].x >= BOARD_SIZE ||
            snake.body[0].y < 0 || snake.body[0].y >= BOARD_SIZE) {
            running = 0;
        }
        for (int i = 1; i < snake.size; i++) {
            if (snake.body[0].x == snake.body[i].x && snake.body[0].y == snake.body[i].y) {
                running = 0;
            }
        }

        // Check for food collisions
        if (checkCollision(&snake, &food)) {
            // Increase the snake's size
            snake.size++;

            // Generate new food
            initFood(&food);
        }

        // Update the board
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                board[i][j] = ' ';
            }
        }
        for (int i = 0; i < snake.size; i++) {
            board[snake.body[i].x][snake.body[i].y] = 'O';
        }
        board[food.pos.x][food.pos.y] = '*';

        // Print the board
        printBoard(board);
    }

    printf("Game over!\n");

    return 0;
}