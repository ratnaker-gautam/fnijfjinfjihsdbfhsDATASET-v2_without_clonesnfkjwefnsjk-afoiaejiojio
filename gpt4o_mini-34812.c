//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define TOTAL_INVADERS 5

char field[HEIGHT][WIDTH];
int playerPos = WIDTH / 2;
int invaderPos[TOTAL_INVADERS];

struct termios original_tio, new_tio;

void setup_terminal() {
    tcgetattr(STDIN_FILENO, &original_tio);
    new_tio = original_tio;
    new_tio.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &new_tio);
}

void reset_terminal() {
    tcsetattr(STDIN_FILENO, TCSANOW, &original_tio);
}

int kbhit() {
    struct termios oldt;
    tcgetattr(STDIN_FILENO, &oldt);
    struct termios newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    int ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void initialize_game() {
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            field[i][j] = ' ';
        }
    }

    for(int i = 0; i < TOTAL_INVADERS; i++) {
        invaderPos[i] = rand() % (WIDTH - 2) + 1; // Random position for invaders
    }
}

void draw_game() {
    system("clear");
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            if (i == HEIGHT - 1 && j == playerPos)
                printf("^");
            else if (i == 0 && (j < TOTAL_INVADERS))
                printf("X");
            else if (i == HEIGHT - 2 && invaderPos[j] == j)
                printf("V");
            else
                printf("%c", field[i][j]);
        }
        printf("\n");
    }
}

void update_game() {
    // Uncomment to enable movement of invaders
    /* for(int i = 0; i < TOTAL_INVADERS; i++) {
        if (invaderPos[i] < HEIGHT - 2) {
            invaderPos[i]++;
        }
        if (invaderPos[i] == HEIGHT - 1) {
            printf("Game Over!\n");
            exit(0);
        }
    } */
}

void handle_input() {
    if(kbhit()) {
        char ch = getchar();
        if(ch == 'a' && playerPos > 0) playerPos--;
        else if(ch == 'd' && playerPos < WIDTH - 1) playerPos++;
        else if(ch == 'q') {
            printf("Exiting game!\n");
            exit(0);
        }
    }
}

int main() {
    setup_terminal();
    initialize_game();

    while(1) {
        draw_game();
        handle_input();
        update_game();
        usleep(100000); // Control the speed of game loop
    }

    reset_terminal();
    return 0;
}