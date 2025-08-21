//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define MAX_FOOD 5

char grid[HEIGHT][WIDTH];
int player_x, player_y;
int food_count = 0;

void init_game();
void draw_grid();
void place_food();
void move_player(char direction);
int kbhit();
char getch();
void play_game();
void cleanup();

int main() {
    init_game();
    play_game();
    cleanup();
    return 0;
}

void init_game() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = ' ';
        }
    }
    
    player_x = WIDTH / 2;
    player_y = HEIGHT / 2;
    grid[player_y][player_x] = 'P';

    place_food();
}

void draw_grid() {
    system("clear"); // Clear the console for UNIX/Linux
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(grid[i][j]);
        }
        putchar('\n');
    }
    printf("Food collected: %d/%d\n", food_count, MAX_FOOD);
}

void place_food() {
    while (food_count < MAX_FOOD) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;

        // Ensure food does not spawn on the player
        if (grid[y][x] == ' ') {
            grid[y][x] = 'F';
            food_count++;
        }
    }
}

void move_player(char direction) {
    grid[player_y][player_x] = ' ';

    if (direction == 'w' && player_y > 0) player_y--;   // up
    else if (direction == 's' && player_y < HEIGHT - 1) player_y++; // down
    else if (direction == 'a' && player_x > 0) player_x--;   // left
    else if (direction == 'd' && player_x < WIDTH - 1) player_x++; // right

    // Check for food consumption
    if (grid[player_y][player_x] == 'F') {
        food_count--;
        grid[player_y][player_x] = ' ';
        place_food();
    } else {
        grid[player_y][player_x] = 'P';
    }
}

int kbhit() {
    struct termios oldt, newt;
    tcgetattr(0, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSANOW, &newt);
    int character_available = 0;
    if (read(0, &character_available, 1) > 0) {
        tcsetattr(0, TCSANOW, &oldt);
        return 1;
    }
    tcsetattr(0, TCSANOW, &oldt);
    return 0;
}

char getch() {
    char ch;
    struct termios oldt, newt;
    tcgetattr(0, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSANOW, &newt);
    read(0, &ch, 1);
    tcsetattr(0, TCSANOW, &oldt);
    return ch;
}

void play_game() {
    while (food_count > 0) {
        draw_grid();
        if (kbhit()) {
            char input = getch();
            if (input == 'q') break; // quit game
            move_player(input);
        }
        usleep(100000); // Sleep for a short period to control game speed
    }
    printf("Game Over! You've collected all the food!\n");
}

void cleanup() {
    // If there was any resource to cleanup, we'd do it here.
}