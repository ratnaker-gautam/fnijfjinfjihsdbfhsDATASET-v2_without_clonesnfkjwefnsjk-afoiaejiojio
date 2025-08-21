//GEMINI-pro DATASET v1.0 Category: Game ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point start, end;
} Line;

typedef struct {
    int width, height;
    char **grid;
} Board;

typedef struct {
    Line *lines;
    int num_lines;
} Snake;

typedef struct {
    Board *board;
    Snake *snake;
    Point food;
} Game;

bool init_game(Game *game, int width, int height) {
    game->board = malloc(sizeof(Board));
    if (!game->board) {
        return false;
    }
    game->board->width = width;
    game->board->height = height;
    game->board->grid = malloc(sizeof(char *) * height);
    if (!game->board->grid) {
        free(game->board);
        return false;
    }
    for (int i = 0; i < height; i++) {
        game->board->grid[i] = malloc(sizeof(char) * width);
        if (!game->board->grid[i]) {
            for (int j = i - 1; j >= 0; j--) {
                free(game->board->grid[j]);
            }
            free(game->board->grid);
            free(game->board);
            return false;
        }
    }
    game->snake = malloc(sizeof(Snake));
    if (!game->snake) {
        for (int i = 0; i < height; i++) {
            free(game->board->grid[i]);
        }
        free(game->board->grid);
        free(game->board);
        return false;
    }
    game->snake->lines = malloc(sizeof(Line) * width * height);
    if (!game->snake->lines) {
        free(game->snake);
        for (int i = 0; i < height; i++) {
            free(game->board->grid[i]);
        }
        free(game->board->grid);
        free(game->board);
        return false;
    }
    game->snake->num_lines = 0;
    game->food.x = -1;
    game->food.y = -1;
    return true;
}

void free_game(Game *game) {
    for (int i = 0; i < game->board->height; i++) {
        free(game->board->grid[i]);
    }
    free(game->board->grid);
    free(game->board);
    free(game->snake->lines);
    free(game->snake);
}

void draw_game(Game *game) {
    for (int i = 0; i < game->board->height; i++) {
        for (int j = 0; j < game->board->width; j++) {
            if (i == game->food.y && j == game->food.x) {
                printf("F");
            } else {
                bool found = false;
                for (int k = 0; k < game->snake->num_lines; k++) {
                    if (i == game->snake->lines[k].start.y && j == game->snake->lines[k].start.x) {
                        printf("H");
                        found = true;
                        break;
                    }
                }
                if (!found) {
                    printf(" ");
                }
            }
        }
        printf("\n");
    }
}

bool move_snake(Game *game, int dx, int dy) {
    Point new_start = {game->snake->lines[game->snake->num_lines - 1].end.x + dx, game->snake->lines[game->snake->num_lines - 1].end.y + dy};
    if (new_start.x < 0 || new_start.x >= game->board->width || new_start.y < 0 || new_start.y >= game->board->height) {
        return false;
    }
    for (int i = 0; i < game->snake->num_lines; i++) {
        if (new_start.x == game->snake->lines[i].start.x && new_start.y == game->snake->lines[i].start.y) {
            return false;
        }
    }
    if (new_start.x == game->food.x && new_start.y == game->food.y) {
        game->food.x = -1;
        game->food.y = -1;
    } else {
        for (int i = 0; i < game->snake->num_lines - 1; i++) {
            game->snake->lines[i] = game->snake->lines[i + 1];
        }
        game->snake->num_lines--;
    }
    Line new_line = {new_start, {new_start.x + dx, new_start.y + dy}};
    game->snake->lines[game->snake->num_lines++] = new_line;
    return true;
}

void generate_food(Game *game) {
    if (game->food.x == -1 && game->food.y == -1) {
        do {
            game->food.x = rand() % game->board->width;
            game->food.y = rand() % game->board->height;
        } while (game->food.x == game->snake->lines[game->snake->num_lines - 1].start.x && game->food.y == game->snake->lines[game->snake->num_lines - 1].start.y);
    }
}

int main() {
    srand(time(NULL));
    Game game;
    if (!init_game(&game, 20, 20)) {
        printf("Error: Could not initialize game.\n");
        return 1;
    }
    draw_game(&game);
    while (true) {
        generate_food(&game);
        char c = getchar();
        bool moved = false;
        switch (c) {
            case 'w':
                moved = move_snake(&game, 0, -1);
                break;
            case 'a':
                moved = move_snake(&game, -1, 0);
                break;
            case 's':
                moved = move_snake(&game, 0, 1);
                break;
            case 'd':
                moved = move_snake(&game, 1, 0);
                break;
        }
        if (!moved) {
            break;
        }
        draw_game(&game);
    }
    free_game(&game);
    return 0;
}