//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define NUM_GHOSTS 4

char maze[HEIGHT][WIDTH + 1] = {
    "###################",
    "#........#........#",
    "#.#####..#.#######.#",
    "#.....#..........#.#",
    "#.###.####.###.###.#",
    "#.#........#.....#.#",
    "#.#####.###.###.###.",
    "#.......#.#.......#.",
    "###################",
};

int pac_x, pac_y;
int ghosts[NUM_GHOSTS][2];
int items = 0;

void initialize_game() {
    pac_x = 1; pac_y = 1;
    items = 0;
    for (int i = 0; i < NUM_GHOSTS; ++i) {
        ghosts[i][0] = rand() % (HEIGHT - 2) + 1;
        ghosts[i][1] = rand() % (WIDTH - 2) + 1;
    }
}

void print_maze() {
    system("clear");
    for (int i = 0; i < HEIGHT; ++i) {
        printf("%s\n", maze[i]);
    }
    printf("Pac-Man: (%d, %d)   Items collected: %d\n", pac_x, pac_y, items);
}

int kbhit(void) {
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    int ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    if (ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void move_pacman(char direction) {
    int new_x = pac_x, new_y = pac_y;

    if (direction == 'w') new_x--;
    if (direction == 's') new_x++;
    if (direction == 'a') new_y--;
    if (direction == 'd') new_y++;

    // Check for walls
    if (maze[new_x][new_y] != '#') {
        pac_x = new_x;
        pac_y = new_y;

        // Collect items
        if (maze[pac_x][pac_y] == '.') {
            items++;
            maze[pac_x][pac_y] = ' ';
        }
    }
}

void move_ghosts() {
    for (int i = 0; i < NUM_GHOSTS; ++i) {
        int ghost_x = ghosts[i][0];
        int ghost_y = ghosts[i][1];
        int direction = rand() % 4;  // Random direction: 0=up, 1=down, 2=left, 3=right

        int new_x = ghost_x, new_y = ghost_y;
        if (direction == 0) new_x--;
        if (direction == 1) new_x++;
        if (direction == 2) new_y--;
        if (direction == 3) new_y++;

        // Check for walls
        if (maze[new_x][new_y] != '#') {
            ghosts[i][0] = new_x;
            ghosts[i][1] = new_y;
        }
    }
}

int check_collisions() {
    for (int i = 0; i < NUM_GHOSTS; ++i) {
        if (ghosts[i][0] == pac_x && ghosts[i][1] == pac_y) {
            return 1; // Collision occurred
        }
    }
    return 0; // No collision
}

int main() {
    srand(time(0));
    initialize_game();

    while (1) {
        print_maze();
        move_ghosts();

        if (check_collisions()) {
            printf("Game Over! You were caught by a ghost!\n");
            break;
        }

        if (kbhit()) {
            char input = getchar();
            if (input == 'q') {
                printf("You quit the game!\n");
                break;
            }
            move_pacman(input);
        }
        
        usleep(300000); // Control game speed
    }

    return 0;
}