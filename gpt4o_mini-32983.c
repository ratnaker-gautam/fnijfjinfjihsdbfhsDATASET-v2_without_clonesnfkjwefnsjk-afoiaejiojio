//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <string.h>

#define WIDTH 30
#define HEIGHT 20
#define NUM_ALIENS 5
#define ALIEN_CHAR 'A'
#define PLAYER_CHAR 'V'
#define BULLET_CHAR '|'
#define EMPTY_CHAR ' '

struct Alien {
    int x;
    int y;
};

struct Player {
    int x;
    int y;
};

struct Bullet {
    int x;
    int y;
};

struct GameState {
    struct Alien aliens[NUM_ALIENS];
    struct Player player;
    struct Bullet bullet;
    int bullet_active;
    int score;
};

int kbhit(void) {
    struct termios oldt, newt;
    int ch;
    int oldf;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    ch = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    return ch;
}

void initialize_game(struct GameState *state) {
    state->player.x = WIDTH / 2;
    state->player.y = HEIGHT - 1;
    state->bullet_active = 0;
    state->score = 0;

    for (int i = 0; i < NUM_ALIENS; i++) {
        state->aliens[i].x = rand() % WIDTH;
        state->aliens[i].y = i;
    }
}

void draw_game(struct GameState *state) {
    system("clear");
    char screen[HEIGHT][WIDTH + 1];

    memset(screen, EMPTY_CHAR, sizeof(screen));
    
    for (int i = 0; i < HEIGHT; i++) {
        screen[i][WIDTH] = '\0';
    }

    // Draw aliens
    for (int i = 0; i < NUM_ALIENS; i++) {
        if (state->aliens[i].y >= 0 && state->aliens[i].y < HEIGHT) {
            screen[state->aliens[i].y][state->aliens[i].x] = ALIEN_CHAR;
        }
    }

    // Draw player
    screen[state->player.y][state->player.x] = PLAYER_CHAR;
    
    // Draw bullet
    if (state->bullet_active) {
        screen[state->bullet.y][state->bullet.x] = BULLET_CHAR;
    }

    // Print the screen
    for (int i = 0; i < HEIGHT; i++) {
        printf("%s\n", screen[i]);
    }

    printf("Score: %d\n", state->score);
}

void update_bullet(struct GameState *state) {
    if (state->bullet_active) {
        state->bullet.y--;
        if (state->bullet.y < 0) {
            state->bullet_active = 0;
        }
    }
}

int check_collision(struct GameState *state) {
    for (int i = 0; i < NUM_ALIENS; i++) {
        if (state->aliens[i].y == state->bullet.y && state->aliens[i].x == state->bullet.x) {
            state->bullet_active = 0;
            state->score += 10;
            state->aliens[i].y = -1; // Remove the alien by moving it off screen
        }
    }
    return 0;
}

void move_aliens(struct GameState *state) {
    for (int i = 0; i < NUM_ALIENS; i++) {
        state->aliens[i].y++;
        if (state->aliens[i].y >= HEIGHT) {
            state->aliens[i].y = -1; // Reset alien to be removed
        }
    }
}

void handle_input(struct GameState *state) {
    if (kbhit()) {
        char ch = getchar();
        switch (ch) {
            case 'a':
                if (state->player.x > 0) state->player.x--;
                break;
            case 'd':
                if (state->player.x < WIDTH - 1) state->player.x++;
                break;
            case ' ':
                if (!state->bullet_active) {
                    state->bullet.x = state->player.x;
                    state->bullet.y = state->player.y - 1;
                    state->bullet_active = 1;
                }
                break;
            case 'q':
                exit(0);
        }
    }
}

int main(void) {
    struct GameState gameState;
    initialize_game(&gameState);

    while (1) {
        draw_game(&gameState);
        handle_input(&gameState);
        update_bullet(&gameState);
        check_collision(&gameState);
        move_aliens(&gameState);
        usleep(200000); // Sleep for a bit to slow down the game loop
    }

    return 0;
}