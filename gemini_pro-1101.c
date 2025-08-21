//GEMINI-pro DATASET v1.0 Category: Space Invaders Game Clone ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 80   // Terminal width
#define HEIGHT 25  // Terminal height
#define FPS 60     // Frames per second

enum {
    PLAYER,
    ENEMY,
    BULLET,
    BORDER,
};

struct Object {
    int x, y;
    int type;
    int alive;
};

struct Game {
    struct Object objects[100];
    int num_objects;
};

void init_game(struct Game *game) {
    game->num_objects = 0;

    // Create player
    struct Object player = { .x = WIDTH / 2, .y = HEIGHT - 2, .type = PLAYER, .alive = 1 };
    game->objects[game->num_objects++] = player;

    // Create enemies
    for (int i = 0; i < 10; i++) {
        struct Object enemy = { .x = rand() % WIDTH, .y = rand() % (HEIGHT / 2), .type = ENEMY, .alive = 1 };
        game->objects[game->num_objects++] = enemy;
    }

    // Create borders
    for (int i = 0; i < WIDTH; i++) {
        struct Object border = { .x = i, .y = 0, .type = BORDER, .alive = 1 };
        game->objects[game->num_objects++] = border;
    }
    for (int i = 0; i < WIDTH; i++) {
        struct Object border = { .x = i, .y = HEIGHT - 1, .type = BORDER, .alive = 1 };
        game->objects[game->num_objects++] = border;
    }
    for (int i = 0; i < HEIGHT; i++) {
        struct Object border = { .x = 0, .y = i, .type = BORDER, .alive = 1 };
        game->objects[game->num_objects++] = border;
    }
    for (int i = 0; i < HEIGHT; i++) {
        struct Object border = { .x = WIDTH - 1, .y = i, .type = BORDER, .alive = 1 };
        game->objects[game->num_objects++] = border;
    }
}

void draw_game(struct Game *game) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            struct Object *obj = NULL;
            for (int k = 0; k < game->num_objects; k++) {
                if (game->objects[k].x == j && game->objects[k].y == i) {
                    obj = &game->objects[k];
                    break;
                }
            }
            if (obj) {
                switch (obj->type) {
                    case PLAYER: printf("█"); break;
                    case ENEMY: printf("█"); break;
                    case BULLET: printf("█"); break;
                    case BORDER: printf("█"); break;
                }
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void update_game(struct Game *game) {
    // Move player
    int ch = getchar();
    switch (ch) {
        case 'a':
            game->objects[0].x--;
            break;
        case 'd':
            game->objects[0].x++;
            break;
        case 'w':
            game->objects[0].y--;
            break;
        case 's':
            game->objects[0].y++;
            break;
        case ' ':
            // Shoot bullet
            struct Object bullet = { .x = game->objects[0].x, .y = game->objects[0].y - 1, .type = BULLET, .alive = 1 };
            game->objects[game->num_objects++] = bullet;
            break;
    }

    // Move enemies
    for (int i = 0; i < game->num_objects; i++) {
        if (game->objects[i].type == ENEMY) {
            game->objects[i].y++;
            if (game->objects[i].y >= HEIGHT) {
                game->objects[i].alive = 0;
            }
        }
    }

    // Move bullets
    for (int i = 0; i < game->num_objects; i++) {
        if (game->objects[i].type == BULLET) {
            game->objects[i].y--;
            if (game->objects[i].y <= 0) {
                game->objects[i].alive = 0;
            }
        }
    }

    // Check collisions
    for (int i = 0; i < game->num_objects; i++) {
        if (game->objects[i].type == ENEMY) {
            for (int j = 0; j < game->num_objects; j++) {
                if (game->objects[j].type == BULLET && game->objects[i].x == game->objects[j].x && game->objects[i].y == game->objects[j].y) {
                    game->objects[i].alive = 0;
                    game->objects[j].alive = 0;
                }
            }
        }
    }

    // Remove dead objects
    for (int i = 0; i < game->num_objects;) {
        if (!game->objects[i].alive) {
            game->num_objects--;
            for (int j = i; j < game->num_objects; j++) {
                game->objects[j] = game->objects[j + 1];
            }
        } else {
            i++;
        }
    }
}

int main() {
    srand(time(NULL));

    struct Game game;
    init_game(&game);

    while (1) {
        draw_game(&game);
        update_game(&game);
        usleep(1000000 / FPS);
    }

    return 0;
}