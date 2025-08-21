//MISTRAL-7B DATASET v1.0 Category: Game of Life ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

typedef struct { int x, y; } Point;

char grid[WIDTH][HEIGHT];
Point neighbours[8] = { {-1, -1}, {-1, 0}, {-1, 1}, {0, -1}, {0, 1}, {1, -1}, {1, 0}, {1, 1} };

bool is_alive(int x, int y) {
 return grid[x][y] != '.';
}

int count_neighbours_alive(int x, int y) {
 int count = 0;
 for (int i = 0; i < 8; i++) {
 int nx = x + neighbours[i].x, ny = y + neighbours[i].y;
 if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT && is_alive(nx, ny))
 count++;
 }
 return count;
}

void print_grid() {
 for (int i = 0; i < HEIGHT; i++) {
 for (int j = 0; j < WIDTH; j++)
 printf("%c", grid[j][i]);
 printf("\n");
 }
}

void update_grid() {
 for (int i = 0; i < WIDTH; i++)
 for (int j = 0; j < HEIGHT; j++) {
 int alive_neighbours = count_neighbours_alive(i, j);
 if (is_alive(i, j) && (alive_neighbours < 2 || alive_neighbours > 3)) {
 grid[i][j] = '.';
 } else if (!is_alive(i, j) && alive_neighbours == 3) {
 grid[i][j] = 'O';
 }
 }
}

int main() {
 srand(time(NULL));
 int live_cells = WIDTH * HEIGHT / 2;
 for (int i = 0; i < live_cells; i++) {
 int x, y;
 do {
 x = rand() % WIDTH;
 y = rand() % HEIGHT;
 } while (is_alive(x, y));
 grid[x][y] = 'O';
}

printf("Sherlock, I have set up the initial conditions for our experiment.\n");
printf("Observe the grid carefully and report any unusual occurrences.\n");
print_grid();

while (true) {
 update_grid();
 print_grid();
 sleep(1000);
}

return 0;
}