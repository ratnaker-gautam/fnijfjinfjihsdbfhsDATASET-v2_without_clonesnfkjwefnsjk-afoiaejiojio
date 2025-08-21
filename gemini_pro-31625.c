//GEMINI-pro DATASET v1.0 Category: Space Invaders Game Clone ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants
#define SCREEN_WIDTH 80
#define SCREEN_HEIGHT 25
#define PLAYER_WIDTH 5
#define PLAYER_HEIGHT 3
#define ENEMY_WIDTH 5
#define ENEMY_HEIGHT 3
#define NUM_ENEMIES 10

// Data structures
typedef struct {
    int x, y;
} Point;

typedef struct {
    Point position;
    int width, height;
} Entity;

// Functions
void initialize_game(void);
void update_game(void);
void render_game(void);
void check_collision(void);
void move_player(int);
void move_enemies(void);
void fire_bullet(void);
void check_bullet_collision(void);

// Global variables
Entity player;
Entity enemies[NUM_ENEMIES];
Point bullet;
int score;
int lives;

int main(void) {
    // Initialize the game
    initialize_game();

    // Game loop
    while (lives > 0) {
        // Update the game
        update_game();

        // Render the game
        render_game();
    }

    // Game over
    printf("Game over!\n");
    printf("Score: %d\n", score);

    return 0;
}

void initialize_game(void) {
    // Initialize the player
    player.position.x = SCREEN_WIDTH / 2;
    player.position.y = SCREEN_HEIGHT - PLAYER_HEIGHT;
    player.width = PLAYER_WIDTH;
    player.height = PLAYER_HEIGHT;

    // Initialize the enemies
    for (int i = 0; i < NUM_ENEMIES; i++) {
        enemies[i].position.x = rand() % (SCREEN_WIDTH - ENEMY_WIDTH);
        enemies[i].position.y = rand() % (SCREEN_HEIGHT - ENEMY_HEIGHT);
        enemies[i].width = ENEMY_WIDTH;
        enemies[i].height = ENEMY_HEIGHT;
    }

    // Initialize the bullet
    bullet.x = -1;
    bullet.y = -1;

    // Initialize the score and lives
    score = 0;
    lives = 3;
}

void update_game(void) {
    // Get input from the player
    int input = getchar();

    // Move the player
    move_player(input);

    // Move the enemies
    move_enemies();

    // Check for collision between the player and the enemies
    check_collision();

    // Fire a bullet
    if (input == ' ') {
        fire_bullet();
    }

    // Check for collision between the bullet and the enemies
    check_bullet_collision();
}

void render_game(void) {
    // Clear the screen
    system("cls");

    // Draw the player
    for (int i = 0; i < player.height; i++) {
        for (int j = 0; j < player.width; j++) {
            printf("*");
        }
        printf("\n");
    }

    // Draw the enemies
    for (int i = 0; i < NUM_ENEMIES; i++) {
        for (int j = 0; j < enemies[i].height; j++) {
            for (int k = 0; k < enemies[i].width; k++) {
                printf("*");
            }
            printf("\n");
        }
    }

    // Draw the bullet
    if (bullet.x != -1 && bullet.y != -1) {
        printf("|\n");
    }

    // Display the score and lives
    printf("Score: %d Lives: %d\n", score, lives);
}

void check_collision(void) {
    for (int i = 0; i < NUM_ENEMIES; i++) {
        if (player.position.x + player.width >= enemies[i].position.x &&
            player.position.x <= enemies[i].position.x + enemies[i].width &&
            player.position.y + player.height >= enemies[i].position.y &&
            player.position.y <= enemies[i].position.y + enemies[i].height) {
            lives--;
            enemies[i].position.x = rand() % (SCREEN_WIDTH - ENEMY_WIDTH);
            enemies[i].position.y = rand() % (SCREEN_HEIGHT - ENEMY_HEIGHT);
        }
    }
}

void move_player(int input) {
    switch (input) {
        case 'a':
            if (player.position.x > 0) {
                player.position.x--;
            }
            break;
        case 'd':
            if (player.position.x + player.width < SCREEN_WIDTH) {
                player.position.x++;
            }
            break;
    }
}

void move_enemies(void) {
    for (int i = 0; i < NUM_ENEMIES; i++) {
        enemies[i].position.y++;

        if (enemies[i].position.y >= SCREEN_HEIGHT) {
            enemies[i].position.x = rand() % (SCREEN_WIDTH - ENEMY_WIDTH);
            enemies[i].position.y = 0;
        }
    }
}

void fire_bullet(void) {
    if (bullet.x == -1 && bullet.y == -1) {
        bullet.x = player.position.x + player.width / 2;
        bullet.y = player.position.y - 1;
    }
}

void check_bullet_collision(void) {
    if (bullet.x != -1 && bullet.y != -1) {
        for (int i = 0; i < NUM_ENEMIES; i++) {
            if (bullet.x + 1 >= enemies[i].position.x &&
                bullet.x <= enemies[i].position.x + enemies[i].width &&
                bullet.y >= enemies[i].position.y &&
                bullet.y <= enemies[i].position.y + enemies[i].height) {
                score++;
                enemies[i].position.x = rand() % (SCREEN_WIDTH - ENEMY_WIDTH);
                enemies[i].position.y = rand() % (SCREEN_HEIGHT - ENEMY_HEIGHT);
                bullet.x = -1;
                bullet.y = -1;
            }
        }

        bullet.y--;

        if (bullet.y < 0) {
            bullet.x = -1;
            bullet.y = -1;
        }
    }
}