//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <stdbool.h>

#define WIDTH 30
#define HEIGHT 20
#define MAX_INVADERS 10

char screen[HEIGHT][WIDTH + 1];
int player_pos = WIDTH / 2;
int invaders_pos[MAX_INVADERS];
bool game_over = false;

// Function to configure terminal settings for non-blocking input
void set_conio_terminal_mode() {
    struct termios new_settings;
    tcgetattr(0, &new_settings);
    new_settings.c_lflag &= ~ICANON;
    new_settings.c_lflag &= ~ECHO;
    new_settings.c_cc[VMIN] = 1; 
    new_settings.c_cc[VTIME] = 0; 
    tcsetattr(0, TCSANOW, &new_settings);
}

// Function to reset terminal settings
void reset_terminal_settings() {
    struct termios new_settings;
    tcgetattr(0, &new_settings);
    new_settings.c_lflag |= ICANON;
    new_settings.c_lflag |= ECHO;
    tcsetattr(0, TCSANOW, &new_settings);
}

// Function to check if keyboard key is pressed
int kbhit() {
    struct termios oldt, newt;
    int ch;
    int oldf;
    tcgetattr(0, &oldt);
    newt = oldt;
    newt.c_lflag &= ~ICANON;
    newt.c_lflag &= ~ECHO;
    tcsetattr(0, TCSANOW, &newt);
    oldf = fcntl(0, F_GETFL, 0);
    fcntl(0, F_SETFL, oldf | O_NONBLOCK);

    ch = getchar();

    tcsetattr(0, TCSANOW, &oldt);
    fcntl(0, F_SETFL, oldf);

    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

// Function to draw the game screen
void draw_screen() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        printf("%s\n", screen[i]);
    }
}

// Function to initialize the game
void init_game() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            screen[i][j] = ' ';
        }
        screen[i][WIDTH] = '\0';
    }
    
    for (int i = 0; i < MAX_INVADERS; i++) {
        invaders_pos[i] = -1;
    }
    
    for (int i = 0; i < 5; i++) {
        invaders_pos[i] = (rand() % (WIDTH - 1));
    }
}

// Function to update game state
void update_game() {
    if (game_over) return;

    for (int i = 0; i < MAX_INVADERS; i++) {
        if (invaders_pos[i] != -1) {
            screen[0][invaders_pos[i]] = 'V'; // Draw invader
        }
    }

    screen[HEIGHT - 1][player_pos] = 'A'; // Draw player
}

// Function to handle user input
void input_handler() {
    if (kbhit()) {
        char ch = getchar();
        if (ch == 'q') {
            game_over = true;
        }
        if (ch == 'a' && player_pos > 0) {
            player_pos--;
        }
        if (ch == 'd' && player_pos < WIDTH - 1) {
            player_pos++;
        }
    }
}

// Main game loop
int main() {
    set_conio_terminal_mode();
    init_game();

    while (!game_over) {
        update_game();
        draw_screen();
        input_handler();
        usleep(50000); // Control the game speed
    }

    reset_terminal_settings();
    printf("Game Over! Thanks for playing!\n");
    return 0;
}