//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 80
#define HEIGHT 25

// A struct to represent a star
typedef struct {
    int x, y;      // The coordinates of the star
    float color;  // The color of the star (0-1)
} Star;

// A struct to represent the player's ship
typedef struct {
    int x, y;      // The coordinates of the ship
    float health;  // The health of the ship (0-1)
} Ship;

// A struct to represent a bullet
typedef struct {
    int x, y;      // The coordinates of the bullet
    float speed;  // The speed of the bullet
} Bullet;

// An array of stars
Star stars[100];

// The player's ship
Ship ship;

// An array of bullets
Bullet bullets[100];

// The main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the stars
    for (int i = 0; i < 100; i++) {
        stars[i].x = rand() % WIDTH;
        stars[i].y = rand() % HEIGHT;
        stars[i].color = rand() / (float)RAND_MAX;
    }

    // Initialize the player's ship
    ship.x = WIDTH / 2;
    ship.y = HEIGHT / 2;
    ship.health = 1.0f;

    // Initialize the bullets
    for (int i = 0; i < 100; i++) {
        bullets[i].x = -1;
        bullets[i].y = -1;
        bullets[i].speed = 0.0f;
    }

    // The main game loop
    while (ship.health > 0.0f) {
        // Handle input
        char input;
        scanf("%c", &input);

        switch (input) {
            case 'w':
                ship.y -= 1;
                break;
            case 's':
                ship.y += 1;
                break;
            case 'a':
                ship.x -= 1;
                break;
            case 'd':
                ship.x += 1;
                break;
            case ' ':
                // Fire a bullet
                for (int i = 0; i < 100; i++) {
                    if (bullets[i].x == -1) {
                        bullets[i].x = ship.x;
                        bullets[i].y = ship.y;
                        bullets[i].speed = 0.5f;
                        break;
                    }
                }
                break;
        }

        // Update the stars
        for (int i = 0; i < 100; i++) {
            stars[i].x += (rand() / (float)RAND_MAX) * 0.1f;
            stars[i].y += (rand() / (float)RAND_MAX) * 0.1f;
            if (stars[i].x < 0.0f) stars[i].x = WIDTH;
            if (stars[i].x > WIDTH) stars[i].x = 0.0f;
            if (stars[i].y < 0.0f) stars[i].y = HEIGHT;
            if (stars[i].y > HEIGHT) stars[i].y = 0.0f;
        }

        // Update the bullets
        for (int i = 0; i < 100; i++) {
            if (bullets[i].x != -1) {
                bullets[i].x += bullets[i].speed;
                if (bullets[i].x > WIDTH) bullets[i].x = -1;
            }
        }

        // Check for collisions
        for (int i = 0; i < 100; i++) {
            if (bullets[i].x != -1 && sqrt(pow(bullets[i].x - ship.x, 2) + pow(bullets[i].y - ship.y, 2)) < 10.0f) {
                ship.health -= 0.1f;
                bullets[i].x = -1;
            }
        }

        // Draw the screen
        printf("\033[2J\033[0;0H");
        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {
                // Draw the stars
                for (int i = 0; i < 100; i++) {
                    if (stars[i].x == x && stars[i].y == y) {
                        printf("*");
                        break;
                    }
                }

                // Draw the ship
                if (ship.x == x && ship.y == y) {
                    printf("^");
                }

                // Draw the bullets
                for (int i = 0; i < 100; i++) {
                    if (bullets[i].x == x && bullets[i].y == y) {
                        printf("|");
                        break;
                    }
                }

                // Draw empty space
                if (ship.x != x || ship.y != y) {
                    printf(" ");
                }
            }
            printf("\n");
        }

        // Print the player's health
        printf("Health: %.2f\n", ship.health);
    }

    // Game over
    printf("Game over!\n");

    return 0;
}