//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: sophisticated
#include <ncurses.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40
#define NUM_GHOSTS 2

typedef struct {
    int x, y;
} Position;

char maze[HEIGHT][WIDTH + 1] = {
    "############################",
    "#..........#..............#",
    "#.#######.#########.######.#",
    "#.#     #.#         #    #.#",
    "#.# ### #.#######.###.## #.#",
    "#.....#...#     #.#      #.#",
    "#######.###.#####.###.### #.",
    "#.....#.#      #.......#..#.",
    "#.###.#.#.###.###.######.###",
    "#.# .#.# .#   #.#    #.....#",
    "#.# #.#####.###.#.###.#.#####",
    "#.# #...#       .#   #.....#",
    "#.###.#####.##########.#####.",
    "#                #   #      #",
    "#############################",
    "#..........#                #",
    "#.######.###.#######.#######",
    "#.#    #...#     #.#        ",
    "#.### #.### #.### #.# #.####",
    "#.....#.....#....#.# .#....#",
    "#############################",
};

Position pacman = {1, 1};
Position ghosts[NUM_GHOSTS];
int score = 0;

void init_ghosts() {
    for (int i = 0; i < NUM_GHOSTS; i++) {
        ghosts[i].x = rand() % (WIDTH - 2) + 1;
        ghosts[i].y = rand() % (HEIGHT - 2) + 1;
    }
}

void draw_maze() {
    for (int y = 0; y < HEIGHT; y++) {
        mvprintw(y, 0, maze[y]);
    }
}

void draw_pacman() {
    mvprintw(pacman.y, pacman.x, "C");
}

void draw_ghosts() {
    for (int i = 0; i < NUM_GHOSTS; i++) {
        mvprintw(ghosts[i].y, ghosts[i].x, "G");
    }
}

void place_dot(int x, int y) {
    maze[y][x] = '.';
}

void move_pacman(int dy, int dx) {
    int new_x = pacman.x + dx;
    int new_y = pacman.y + dy;

    if (maze[new_y][new_x] != '#') {
        pacman.x = new_x;
        pacman.y = new_y;

        if (maze[pacman.y][pacman.x] == '.') {
            score++;
            place_dot(pacman.x, pacman.y);
        }
    }
}

void move_ghosts() {
    for (int i = 0; i < NUM_GHOSTS; i++) {
        int direction = rand() % 4;
        int dx = 0, dy = 0;

        if (direction == 0) dy = -1;     // Move up
        else if (direction == 1) dy = 1;  // Move down
        else if (direction == 2) dx = -1; // Move left
        else if (direction == 3) dx = 1;  // Move right

        int new_x = ghosts[i].x + dx;
        int new_y = ghosts[i].y + dy;

        if (maze[new_y][new_x] != '#') {
            ghosts[i].x = new_x;
            ghosts[i].y = new_y;
        }
    }
}

int check_collision() {
    for (int i = 0; i < NUM_GHOSTS; i++) {
        if (pacman.x == ghosts[i].x && pacman.y == ghosts[i].y) {
            return 1; // Game over
        }
    }
    return 0;
}

int main() {
    srand(time(NULL));
    initscr();
    cbreak();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);

    init_ghosts();
    draw_maze();
    while (1) {
        clear();
        draw_maze();
        draw_pacman();
        draw_ghosts();
        mvprintw(HEIGHT, 0, "Score: %d", score);
        if (check_collision()) {
            mvprintw(HEIGHT + 1, 0, "Game Over! Final Score: %d", score);
            break;
        }

        int ch = getch();
        switch (ch) {
            case KEY_UP:    move_pacman(-1, 0); break;
            case KEY_DOWN:  move_pacman(1, 0); break;
            case KEY_LEFT:  move_pacman(0, -1); break;
            case KEY_RIGHT: move_pacman(0, 1); break;
            case 'q':       goto end_game; // Quit
        }

        move_ghosts();
        refresh();
        usleep(100000);
    }

end_game:
    endwin();
    return 0;
}