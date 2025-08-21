//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define NUM_GHOSTS 3
#define DELAY 100000

char maze[HEIGHT][WIDTH + 1] = {
    "###################",
    "#         ##      #",
    "# ### ##### # #### #",
    "#     #    #      #",
    "####### #### #######",
    "#         ##      #",
    "#  ##### ### #######",
    "#        P#      G#",
    "###################",
    ""
};

int player_x = 7, player_y = 7;
int ghost_x[NUM_GHOSTS] = {1, 8, 12};
int ghost_y[NUM_GHOSTS] = {5, 3, 8};
int score = 0;
int game_over = 0;

void initialize() {
    // Initialize the game
    score = 0;
    game_over = 0;
}

void draw_maze() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        printf("%s\n", maze[i]);
    }
    printf("Score: %d\n", score);
}

void move_player(int dx, int dy) {
    if (maze[player_y + dy][player_x + dx] != '#') {
        player_x += dx;
        player_y += dy;
        if (maze[player_y][player_x] == ' ') {
            maze[player_y][player_x] = 'P'; // Mark player position
            score++;
        }
    }
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    char ch;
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

char get_input() {
    if (kbhit()) {
        return getchar();
    }
    return ' ';
}

void move_ghosts() {
    for (int i = 0; i < NUM_GHOSTS; i++) {
        int direction = rand() % 4; // Random direction
        int dx = 0, dy = 0;
        switch (direction) {
            case 0: dx = 1; break; // Move right
            case 1: dx = -1; break; // Move left
            case 2: dy = 1; break; // Move down
            case 3: dy = -1; break; // Move up
        }
        if (maze[ghost_y[i] + dy][ghost_x[i] + dx] != '#') {
            ghost_x[i] += dx;
            ghost_y[i] += dy;
        }
        
        // Check for game over condition
        if (ghost_x[i] == player_x && ghost_y[i] == player_y) {
            game_over = 1;
        }
    }
}

void place_player() {
    maze[player_y][player_x] = 'P'; // Player marker
}

void place_ghosts() {
    for (int i = 0; i < NUM_GHOSTS; i++) {
        maze[ghost_y[i]][ghost_x[i]] = 'G'; // Ghost marker
    }
}

int main() {
    srand(time(0));
    initialize();
    place_player();
    place_ghosts();

    while (!game_over) {
        draw_maze();
        char input = get_input();
        switch (input) {
            case 'w': move_player(0, -1); break; // Up
            case 's': move_player(0, 1); break; // Down
            case 'a': move_player(-1, 0); break; // Left
            case 'd': move_player(1, 0); break; // Right
        }
        move_ghosts();
        usleep(DELAY);
    }

    printf("Game Over! Final Score: %d\n", score);
    return 0;
}