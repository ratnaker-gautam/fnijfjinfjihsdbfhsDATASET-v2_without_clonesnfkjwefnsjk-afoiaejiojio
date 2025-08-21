//GPT-4o-mini DATASET v1.0 Category: Game ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define NUM_STARS 5

char grid[HEIGHT][WIDTH + 1];
int star_positions[NUM_STARS];

void initialize_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = ' ';
        }
        grid[i][WIDTH] = '\0';  // Null-terminate each row
    }
}

void display_grid() {
    system("clear");  // Clear the terminal (use 'cls' for Windows)
    for (int i = 0; i < HEIGHT; i++) {
        printf("%s\n", grid[i]);
    }
    printf("Catch the stars! Your score: ");
    printf("\033[1;32m%s\033[0m", "0"); // Initial score
    printf("\nUse 'a' to move left, 'd' to move right. Catch them all!\n");
}

void update_stars() {
    for (int i = 0; i < NUM_STARS; i++) {
        if (star_positions[i] >= 0) {
            grid[HEIGHT - 1][star_positions[i]] = '*'; // Place star on grid
            if (rand() % 2 == 0) {
                star_positions[i] = (star_positions[i] + 1) % WIDTH; // Randomise stars
            } else {
                star_positions[i] = rand() % WIDTH; 
            }
        }
    }
}

void clear_stars() {
    for (int i = 0; i < NUM_STARS; i++) {
        if (star_positions[i] >= 0) {
            grid[HEIGHT - 1][star_positions[i]] = ' '; // Clear position of star
        }
    }
}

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

    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }

    return 0;
}

int main() {
    srand(time(NULL));
    initialize_grid();
    for (int i = 0; i < NUM_STARS; i++) {
        star_positions[i] = rand() % WIDTH;
    }

    int score = 0;
    int player_position = WIDTH / 2; // Start player in the middle

    while (1) {
        clear_stars();
        update_stars();
        display_grid();

        if (kbhit()) {
            char c = getchar();
            if (c == 'a' && player_position > 0) {
                player_position--;  // Move left
            }
            if (c == 'd' && player_position < WIDTH - 1) {
                player_position++;  // Move right
            }
        }

        grid[HEIGHT - 2][player_position] = 'P'; // Place player

        for (int i = 0; i < NUM_STARS; i++) {
            if (star_positions[i] == player_position) {
                score++; // Increase score
                star_positions[i] = -1; // Remove the star (caught)
            }
        }

        usleep(200000); // Adding a delay for visibility
    }

    return 0;
}