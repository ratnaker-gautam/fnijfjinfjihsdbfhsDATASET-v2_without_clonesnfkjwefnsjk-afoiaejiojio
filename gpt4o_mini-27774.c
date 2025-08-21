//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define MAX_GHOSTS 2

char maze[HEIGHT][WIDTH] = {
    "###################",
    "#.................#",
    "#.###.###.###.###.#",
    "#...........#.....#",
    "#.###.###.###.###.#",
    "#.....#.........#.#",
    "#.###.#####.###.#.#",
    "#...............#.#",
    "###################"
};

int pacman_x, pacman_y;
int ghost_x[MAX_GHOSTS], ghost_y[MAX_GHOSTS];
int score = 0;

void init_game(){
    pacman_x = 1;
    pacman_y = 1;
    for(int i = 0; i < MAX_GHOSTS; i++){
        ghost_x[i] = 1 + (rand() % 8);
        ghost_y[i] = 1 + (rand() % 6);
    }
}

void draw_maze(){
    system("clear");  // clear the terminal
    for(int i = 0; i < HEIGHT; i++){
        for(int j = 0; j < WIDTH; j++){
            if(i == pacman_y && j == pacman_x) {
                printf("P");
            } else {
                int ghost_found = 0;
                for(int g = 0; g < MAX_GHOSTS; g++){
                    if(ghost_x[g] == j && ghost_y[g] == i) {
                        printf("G");
                        ghost_found = 1;
                        break;
                    }
                }
                if(!ghost_found) {
                    printf("%c", maze[i][j]);
                }
            }
        }
        printf("\n");
    }
    printf("Score: %d\n", score);
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    int c = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    if(c != EOF) {
        ungetc(c, stdin);
        return 1;
    }
    return 0;
}

void move_ghosts(){
    for(int i = 0; i < MAX_GHOSTS; i++){
        int direction = rand() % 4;
        int new_x = ghost_x[i], new_y = ghost_y[i];
        if(direction == 0 && maze[new_y-1][new_x] != '#') new_y--; // up
        if(direction == 1 && maze[new_y+1][new_x] != '#') new_y++; // down
        if(direction == 2 && maze[new_y][new_x-1] != '#') new_x--; // left
        if(direction == 3 && maze[new_y][new_x+1] != '#') new_x++; // right
        ghost_x[i] = new_x;
        ghost_y[i] = new_y;
    }
}

void process_input(char input) {
    int new_x = pacman_x, new_y = pacman_y;
    if(input == 'w' && maze[pacman_y-1][pacman_x] != '#') new_y--; // up
    if(input == 's' && maze[pacman_y+1][pacman_x] != '#') new_y++; // down
    if(input == 'a' && maze[pacman_y][pacman_x-1] != '#') new_x--; // left
    if(input == 'd' && maze[pacman_y][pacman_x+1] != '#') new_x++; // right

    if(maze[new_y][new_x] == '.') {
        score++;
        maze[new_y][new_x] = ' ';
    }

    pacman_x = new_x;
    pacman_y = new_y;
}

int main(){
    init_game();
    while(1){
        draw_maze();
        if(kbhit()) {
            char input = getchar();
            process_input(input);
        }
        move_ghosts();
        usleep(200000);
    }
    return 0;
}