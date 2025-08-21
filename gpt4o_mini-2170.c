//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: funny
#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<termios.h>
#include<fcntl.h>

#define WIDTH 20
#define HEIGHT 10

char grid[HEIGHT][WIDTH];
int pac_x, pac_y;
int ghosts[5][2]; // up to 5 ghosts

void init_game() {
    for(int i=0; i<HEIGHT; i++) {
        for(int j=0; j<WIDTH; j++) {
            grid[i][j] = ' ';
        }
    }
    
    // walls
    for(int i=0; i<HEIGHT; i++) {
        grid[i][0] = '#';
        grid[i][WIDTH-1] = '#';
    }
    for(int j=0; j<WIDTH; j++) {
        grid[0][j] = '#';
        grid[HEIGHT-1][j] = '#';
    }
    
    // pac-man start position
    pac_x = 1;
    pac_y = 1;
    grid[pac_y][pac_x] = 'P';

    // place some cookies
    for(int k=0; k<10; k++) {
        int x = rand() % (WIDTH - 2) + 1;
        int y = rand() % (HEIGHT - 2) + 1;
        if (grid[y][x] == ' ') {
            grid[y][x] = '.';
        }
    }
    
    // spawn some silly ghosts
    for(int g=0; g<5; g++) {
        ghosts[g][0] = rand() % (WIDTH - 2) + 1;
        ghosts[g][1] = rand() % (HEIGHT - 2) + 1;
        grid[ghosts[g][1]][ghosts[g][0]] = 'G';
    }
}

void display() {
    system("clear");
    for(int i=0; i<HEIGHT; i++) {
        for(int j=0; j<WIDTH; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
}

char getch() {
    struct termios oldt, newt;
    char c;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    c = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return c;
}

void move(int dx, int dy) {
    grid[pac_y][pac_x] = ' ';
    if (grid[pac_y + dy][pac_x + dx] != '#') {
        pac_x += dx;
        pac_y += dy;

        // eat cookie
        if (grid[pac_y][pac_x] == '.') {
            printf("Yummy cookie! Nom nom nom!\n");
        }
        grid[pac_y][pac_x] = 'P';
    } else {
        printf("Oops! Can't run through walls!\n");
    }
}

void move_ghosts() {
    for (int g=0; g<5; g++) {
        int old_x = ghosts[g][0];
        int old_y = ghosts[g][1];
        if (rand() % 2) {
            ghosts[g][0] += (rand() % 3 - 1); // random move left, right, or stay
        } else {
            ghosts[g][1] += (rand() % 3 - 1); // random move up, down, or stay
        }

        // Boundary checks & wall checks
        if (grid[ghosts[g][1]][ghosts[g][0]] == '#') {
            ghosts[g][0] = old_x; // revert if wall
            ghosts[g][1] = old_y;
        }

        grid[old_y][old_x] = ' '; // clear old ghost position
        grid[ghosts[g][1]][ghosts[g][0]] = 'G'; // place ghost in new position
    }
}

int main() {
    srand(time(NULL));
    init_game();
    while (1) {
        display();
        
        char input = getch();
        switch(input) {
            case 'w': move(0, -1); break; // up
            case 's': move(0, 1); break;  // down
            case 'a': move(-1, 0); break; // left
            case 'd': move(1, 0); break;  // right
            default: break;
        }

        move_ghosts(); // funny ghosts moving
        
        if (grid[pac_y][pac_x] == 'G') {
            printf("Oh no! Paco got caught by a ghost! Game over!\n");
            return 0;
        }    
    }
    return 0;
}