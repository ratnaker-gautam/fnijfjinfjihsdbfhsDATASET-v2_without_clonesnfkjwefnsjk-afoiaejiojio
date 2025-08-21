//Falcon2-11B DATASET v1.0 Category: Pac-Man Game Clone ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x, y;
    char direction;
} Player;

typedef struct {
    int x, y;
} Obstacle;

typedef struct {
    int x, y;
} Food;

void init_player(Player *player, int x, int y) {
    player->x = x;
    player->y = y;
    player->direction = 'N';
}

void update_player(Player *player, int dx, int dy) {
    switch (player->direction) {
        case 'N':
            player->y += dy;
            break;
        case 'S':
            player->y -= dy;
            break;
        case 'E':
            player->x += dx;
            break;
        case 'W':
            player->x -= dx;
            break;
    }
}

void move_player(Player *player, int dx, int dy) {
    switch (player->direction) {
        case 'N':
            player->y += dy;
            break;
        case 'S':
            player->y -= dy;
            break;
        case 'E':
            player->x += dx;
            break;
        case 'W':
            player->x -= dx;
            break;
    }
}

void draw_player(Player *player) {
    switch (player->direction) {
        case 'N':
            printf("+");
            break;
        case 'S':
            printf("-");
            break;
        case 'E':
            printf("|");
            break;
        case 'W':
            printf("-");
            break;
    }
    printf("x");
    printf("\n");
}

void init_obstacles(Obstacle obstacles[], int n) {
    for (int i = 0; i < n; i++) {
        Obstacle *obstacle = &obstacles[i];
        obstacle->x = rand() % 10;
        obstacle->y = rand() % 10;
    }
}

void draw_obstacles(Obstacle obstacles[], int n) {
    for (int i = 0; i < n; i++) {
        Obstacle *obstacle = &obstacles[i];
        printf("x");
        printf("\n");
    }
}

void init_food(Food food[], int n) {
    for (int i = 0; i < n; i++) {
        Food *food = &food[i];
        food->x = rand() % 10;
        food->y = rand() % 10;
    }
}

void draw_food(Food food[], int n) {
    for (int i = 0; i < n; i++) {
        Food *food = &food[i];
        printf("o");
        printf("\n");
    }
}

void play_game(Player *player, Obstacle obstacles[], Food food[], int n) {
    int dx = 0;
    int dy = 0;

    while (1) {
        printf("Current direction: %c\n", player->direction);

        draw_player(player);
        draw_obstacles(obstacles, n);
        draw_food(food, n);

        scanf("%d %d", &dx, &dy);

        if (dx == -1 && dy == -1) {
            player->direction = 'N';
        } else if (dx == -1 && dy == 0) {
            player->direction = 'W';
        } else if (dx == 0 && dy == -1) {
            player->direction = 'S';
        } else if (dx == 1 && dy == -1) {
            player->direction = 'E';
        } else {
            printf("Invalid input\n");
            continue;
        }

        update_player(player, dx, dy);
        move_player(player, dx, dy);
        draw_player(player);

        if (check_collision(player, obstacles, food)) {
            break;
        }
    }
}

int check_collision(Player player, Obstacle obstacles[], Food food[]) {
    for (int i = 0; i < sizeof(obstacles) / sizeof(Obstacle); i++) {
        if (player.x == obstacles[i].x && player.y == obstacles[i].y) {
            printf("Collision with obstacle %d\n", i);
            return 1;
        }
    }
    for (int i = 0; i < sizeof(food) / sizeof(Food); i++) {
        if (player.x == food[i].x && player.y == food[i].y) {
            printf("You ate the food!\n");
            return 1;
        }
    }
    return 0;
}

int main() {
    srand(time(NULL));

    Player player;
    init_player(&player, 5, 5);

    Obstacle obstacles[10];
    init_obstacles(obstacles, 10);

    Food food[10];
    init_food(food, 10);

    play_game(&player, obstacles, food, sizeof(obstacles) / sizeof(Obstacle));

    return 0;
}