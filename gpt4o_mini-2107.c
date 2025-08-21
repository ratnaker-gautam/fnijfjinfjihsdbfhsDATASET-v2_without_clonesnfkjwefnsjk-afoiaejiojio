//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define RATIONS 10
#define MAX_ENEMIES 5

char maze[HEIGHT][WIDTH];
int player_x, player_y;
int rations_collected = 0;
int enemies[MAX_ENEMIES][2];
int game_over = 0;

void init_game();
void draw_maze();
void place_enemies();
void update_enemies();
int kbhit();
char getch();
void move_player(char move);
void clear_screen();

int main() {
    init_game();
    while (!game_over) {
        clear_screen();
        draw_maze();
        printf("Rations collected: %d/%d\n", rations_collected, RATIONS);
        update_enemies();
        
        if (rations_collected >= RATIONS) {
            printf("Survivor! You've collected all the rations!\n");
            break;
        }
        
        if (kbhit()) {
            char move = getch();
            move_player(move);
        }
        
        usleep(200000); // Control game speed
    }
    if (game_over) {
        printf("You were caught by a mutant! Game Over.\n");
    }
    return 0;
}

void init_game() {
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            maze[y][x] = ' ';
        }
    }

    // Set walls
    for (int x = 0; x < WIDTH; ++x) {
        maze[0][x] = maze[HEIGHT - 1][x] = '#';
    }
    for (int y = 0; y < HEIGHT; ++y) {
        maze[y][0] = maze[y][WIDTH - 1] = '#';
    }

    // Set rations
    for (int i = 0; i < RATIONS; i++) {
        int x, y;
        do {
            x = rand() % (WIDTH - 2) + 1;
            y = rand() % (HEIGHT - 2) + 1;
        } while (maze[y][x] != ' ');
        maze[y][x] = '*';
    }

    player_x = 1;
    player_y = 1;
    maze[player_y][player_x] = 'P';
    
    place_enemies();
}

void draw_maze() {
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            putchar(maze[y][x]);
        }
        putchar('\n');
    }
}

void place_enemies() {
    for (int i = 0; i < MAX_ENEMIES; i++) {
        int x, y;
        do {
            x = rand() % (WIDTH - 2) + 1;
            y = rand() % (HEIGHT - 2) + 1;
        } while (maze[y][x] != ' ');
        maze[y][x] = 'E';
        enemies[i][0] = x;
        enemies[i][1] = y;
    }
}

void update_enemies() {
    for (int i = 0; i < MAX_ENEMIES; i++) {
        if (enemies[i][0] == -1) continue; // Skip if already caught
        
        // Mutant moves randomly around the player
        int direction = rand() % 4; // 0 = up, 1 = down, 2 = left, 3 = right
        int new_x = enemies[i][0];
        int new_y = enemies[i][1];
        
        if (direction == 0 && maze[new_y-1][new_x] != '#') new_y--; // Move up
        else if (direction == 1 && maze[new_y+1][new_x] != '#') new_y++; // Move down
        else if (direction == 2 && maze[new_y][new_x-1] != '#') new_x--; // Move left
        else if (direction == 3 && maze[new_y][new_x+1] != '#') new_x++; // Move right
        
        // Check if the mutant catches the player
        if (new_x == player_x && new_y == player_y) {
            game_over = 1;
            return;
        }

        // Update mutant's position
        maze[enemies[i][1]][enemies[i][0]] = ' '; // Clear old position
        enemies[i][0] = new_x;
        enemies[i][1] = new_y;
        maze[new_y][new_x] = 'E'; // Set new position
    }
}

void move_player(char move) {
    int new_x = player_x;
    int new_y = player_y;

    if (move == 'w') new_y--; // Move up
    else if (move == 's') new_y++; // Move down
    else if (move == 'a') new_x--; // Move left
    else if (move == 'd') new_x++; // Move right

    if (maze[new_y][new_x] != '#' && new_y > 0 && new_y < HEIGHT - 1 && new_x > 0 && new_x < WIDTH - 1) {
        if (maze[new_y][new_x] == '*') {
            rations_collected++;
        }
        
        maze[player_y][player_x] = ' '; // Clear old position
        player_x = new_x;
        player_y = new_y;
        maze[player_y][player_x] = 'P'; // Set new position
    }
}

int kbhit() {
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);

    int oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    int ch = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }

    return 0;
}

char getch() {
    return getchar();
}

void clear_screen() {
    printf("\033[H\033[J");
}