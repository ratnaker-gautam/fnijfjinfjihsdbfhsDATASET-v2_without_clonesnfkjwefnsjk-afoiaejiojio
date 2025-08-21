//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define MAX_GHOSTS 5

typedef struct {
    int x, y;
} Player;

typedef struct {
    int x, y;
} Ghost;

char maze[HEIGHT][WIDTH] = {
    "####################",
    "#........##.......#",
    "#.####..##..##..###",
    "#.####..##........#",
    "#........##..##..##",
    "#.#########..##..##",
    "#.####..#####....##",
    "######.....##.....#",
    "#........##..##..##",
    "####################"
};

Player player;
Ghost ghosts[MAX_GHOSTS];
int ghost_count;

void init_game() {
    player.x = 1;
    player.y = 1;
    
    ghost_count = 0;
    for (int i = 0; i < MAX_GHOSTS; i++) {
        ghosts[i].x = rand() % (WIDTH - 2) + 1; // random x
        ghosts[i].y = rand() % (HEIGHT - 2) + 1; // random y
    }
}

void draw_maze() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == player.y && j == player.x) {
                printf("P");
            } else {
                int is_ghost = 0;
                for (int g = 0; g < ghost_count; g++) {
                    if (ghosts[g].x == j && ghosts[g].y == i) {
                        printf("G");
                        is_ghost = 1;
                        break;
                    }
                }
                if (!is_ghost) {
                    printf("%c", maze[i][j]);
                }
            }
        }
        printf("\n");
    }
}

int kbhit() {
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    int c = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    if (c != EOF) {
        ungetc(c, stdin);
        return 1;
    }
    return 0;
}

void move_ghosts() {
    for (int g = 0; g < ghost_count; g++) {
        int direction = rand() % 4; // 0=up, 1=down, 2=left, 3=right
        int new_x = ghosts[g].x;
        int new_y = ghosts[g].y;

        if (direction == 0 && maze[new_y - 1][new_x] != '#') new_y--;  // Move up
        else if (direction == 1 && maze[new_y + 1][new_x] != '#') new_y++;  // Move down
        else if (direction == 2 && maze[new_y][new_x - 1] != '#') new_x--;  // Move left
        else if (direction == 3 && maze[new_y][new_x + 1] != '#') new_x++;  // Move right

        ghosts[g].x = new_x;
        ghosts[g].y = new_y;
    }
}

void update_player_position(char input) {
    int new_x = player.x;
    int new_y = player.y;

    if (input == 'w' && maze[player.y - 1][player.x] != '#') new_y--; // Up
    else if (input == 's' && maze[player.y + 1][player.x] != '#') new_y++; // Down
    else if (input == 'a' && maze[player.y][player.x - 1] != '#') new_x--; // Left
    else if (input == 'd' && maze[player.y][player.x + 1] != '#') new_x++; // Right

    player.x = new_x;
    player.y = new_y;
}

int main() {
    init_game();
    
    while (1) {
        draw_maze();
        move_ghosts();

        if (kbhit()) {
            char input = getchar();
            update_player_position(input);
        }
        usleep(200000); // Control game speed
    }

    return 0;
}