//Falcon2-11B DATASET v1.0 Category: Space Invaders Game Clone ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x;
    int y;
    int width;
    int height;
    int score;
} Player;

typedef struct {
    int x;
    int y;
    int width;
    int height;
    int speed;
} Enemy;

typedef struct {
    int x;
    int y;
    int width;
    int height;
} Bullet;

Player player;
Enemy enemy[4];
Bullet bullet[10];

void init_game() {
    srand(time(NULL));

    player.x = 100;
    player.y = 50;
    player.width = 10;
    player.height = 10;
    player.score = 0;

    for (int i = 0; i < 4; i++) {
        enemy[i].x = rand() % 800;
        enemy[i].y = rand() % 600;
        enemy[i].width = 10;
        enemy[i].height = 10;
        enemy[i].speed = rand() % 10 + 1;
    }

    for (int i = 0; i < 10; i++) {
        bullet[i].x = player.x;
        bullet[i].y = player.y;
        bullet[i].width = 1;
        bullet[i].height = 1;
    }
}

void update_game() {
    for (int i = 0; i < 4; i++) {
        enemy[i].y += enemy[i].speed;

        if (enemy[i].y >= 600) {
            enemy[i].y = 600;
            enemy[i].speed = rand() % 10 + 1;
        }

        if (enemy[i].y < 0) {
            enemy[i].y = 0;
            enemy[i].speed = rand() % 10 + 1;
        }

        if (player.x >= enemy[i].x && player.x <= enemy[i].x + enemy[i].width && player.y >= enemy[i].y && player.y <= enemy[i].y + enemy[i].height) {
            player.score++;
            enemy[i].y = 600;
        }
    }

    for (int i = 0; i < 10; i++) {
        bullet[i].y += 5;

        if (bullet[i].y > 600) {
            bullet[i].y = 600;
        }

        if (bullet[i].y < 0) {
            bullet[i].y = 0;
        }

        if (player.x >= bullet[i].x && player.x <= bullet[i].x + bullet[i].width && player.y >= bullet[i].y && player.y <= bullet[i].y + bullet[i].height) {
            bullet[i].y = 600;
        }
    }

    if (player.score == 10) {
        printf("Congratulations! You win!\n");
        exit(0);
    }
}

void draw_game() {
    for (int i = 0; i < 4; i++) {
        printf("   ");
        for (int j = 0; j < enemy[i].width; j++) {
            printf(" ");
        }
        printf("  ");
        for (int j = 0; j < enemy[i].height; j++) {
            printf(" ");
        }
        printf(" ");
        for (int j = 0; j < enemy[i].width; j++) {
            printf("#");
        }
        printf("\n");
    }

    printf("   ");
    for (int j = 0; j < player.width; j++) {
        printf(" ");
    }
    printf("  ");
    for (int j = 0; j < player.height; j++) {
        printf(" ");
    }
    printf("  ");
    for (int j = 0; j < player.width; j++) {
        printf("#");
    }
    printf("\n");

    for (int i = 0; i < 10; i++) {
        printf("   ");
        for (int j = 0; j < bullet[i].width; j++) {
            printf(" ");
        }
        printf("  ");
        for (int j = 0; j < bullet[i].height; j++) {
            printf(" ");
        }
        printf("  ");
        for (int j = 0; j < bullet[i].width; j++) {
            printf("#");
        }
        printf("\n");
    }

    printf("Score: %d\n", player.score);
}

int main() {
    init_game();

    while (1) {
        update_game();
        draw_game();
    }

    return 0;
}