//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define ALIEN_COUNT 5

char grid[HEIGHT][WIDTH + 1];
int player_pos = WIDTH / 2;
int alien_positions[ALIEN_COUNT];
int score = 0;
int game_over = 0;

// Function to configure terminal settings for non-blocking input
void setup_terminal() {
    struct termios new_settings;
    tcgetattr(0, &new_settings);
    new_settings.c_lflag &= ~(ICANON | ECHO); // Disable canonical mode and echo
    tcsetattr(0, TCSANOW, &new_settings);
}

// Function to reset terminal settings
void reset_terminal() {
    struct termios new_settings;
    tcgetattr(0, &new_settings);
    new_settings.c_lflag |= (ICANON | ECHO); // Enable canonical mode and echo
    tcsetattr(0, TCSANOW, &new_settings);
}

// Function to check if a key has been pressed
int kbhit() {
    struct termios oldt, newt;
    tcgetattr(0, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSANOW, &newt);
    int oldf = fcntl(0, F_GETFL, 0);
    fcntl(0, F_SETFL, oldf | O_NONBLOCK);
    int ch = getchar();
    tcsetattr(0, TCSANOW, &oldt);
    fcntl(0, F_SETFL, oldf);
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

// Function to initialize the grid and alien positions
void init_game() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = ' ';
        }
        grid[i][WIDTH] = '\0';
    }

    for (int i = 0; i < ALIEN_COUNT; i++) {
        alien_positions[i] = i * 2 + 1; // Spread out the aliens
    }
}

// Function to render the game grid
void render() {
    system("clear");
    printf("Score: %d\n", score);
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == HEIGHT - 1 && j == player_pos) {
                printf("A"); // Player
            } else {
                int alien_found = 0;
                for (int k = 0; k < ALIEN_COUNT; k++) {
                    if (j == alien_positions[k] && i < HEIGHT - 1) {
                        printf("V"); // Alien
                        alien_found = 1;
                        break;
                    }
                }
                if (!alien_found) {
                    printf("%c", grid[i][j]);
                }
            }
        }
        printf("\n");
    }
}

// Function to handle player movement
void move_player(char direction) {
    if (direction == 'a' && player_pos > 0) {
        player_pos--;
    }
    else if (direction == 'd' && player_pos < WIDTH - 1) {
        player_pos++;
    }
}

// Function to drop the alien bombs
void drop_bombs() {
    for (int i = 0; i < ALIEN_COUNT; i++) {
        if (alien_positions[i] < WIDTH && (rand() % 10) < 3) {
            if (rand() % 10 == 0) {
                game_over = 1;
            }
        }
    }
}

// Function to check for winning condition
void check_game_over() {
    for (int i = 0; i < ALIEN_COUNT; i++) {
        if (alien_positions[i] == player_pos) {
            game_over = 1;
        }
    }
}

// Main game loop
int main() {
    setup_terminal();
    init_game();
    srand(time(NULL));
    
    while (!game_over) {
        render();
        drop_bombs();
        check_game_over();
        
        if (kbhit()) {
            char ch = getchar();
            if (ch == 'a' || ch == 'd') {
                move_player(ch);
            }
            if (ch == ' ') {
                score += 10; // Give points for pressing space
            }
        }

        usleep(100000); // Sleep for 0.1 seconds for game speed
    }
    
    reset_terminal();
    printf("Game Over! Your Score: %d\n", score);
    return 0;
}