//GEMINI-pro DATASET v1.0 Category: Game ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef enum {
    UP,
    DOWN,
    LEFT,
    RIGHT
} Direction;

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position position;
    Direction direction;
} Snake;

typedef struct {
    Snake snake;
    int food_x;
    int food_y;
    int score;
} GameState;

void init_game_state(GameState *game_state) {
    game_state->snake.position.x = 10;
    game_state->snake.position.y = 10;
    game_state->snake.direction = RIGHT;
    game_state->food_x = 5;
    game_state->food_y = 5;
    game_state->score = 0;
}

void print_game_state(const GameState *game_state) {
    for (int y = 0; y < 20; y++) {
        for (int x = 0; x < 20; x++) {
            if (x == game_state->snake.position.x && y == game_state->snake.position.y) {
                printf("S");
            } else if (x == game_state->food_x && y == game_state->food_y) {
                printf("F");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
    printf("Score: %d\n", game_state->score);
}

void update_game_state(GameState *game_state) {
    switch (game_state->snake.direction) {
        case UP:
            game_state->snake.position.y--;
            break;
        case DOWN:
            game_state->snake.position.y++;
            break;
        case LEFT:
            game_state->snake.position.x--;
            break;
        case RIGHT:
            game_state->snake.position.x++;
            break;
    }

    if (game_state->snake.position.x == game_state->food_x && game_state->snake.position.y == game_state->food_y) {
        game_state->score++;
        game_state->food_x = rand() % 20;
        game_state->food_y = rand() % 20;
    }
}

int main() {
    srand(time(NULL));

    GameState game_state;
    init_game_state(&game_state);

    while (1) {
        print_game_state(&game_state);
        update_game_state(&game_state);
        // Handle input
        char input;
        scanf(" %c", &input);
        switch (input) {
            case 'w':
                game_state.snake.direction = UP;
                break;
            case 's':
                game_state.snake.direction = DOWN;
                break;
            case 'a':
                game_state.snake.direction = LEFT;
                break;
            case 'd':
                game_state.snake.direction = RIGHT;
                break;
            case 'q':
                return 0;
        }
    }

    return 0;
}