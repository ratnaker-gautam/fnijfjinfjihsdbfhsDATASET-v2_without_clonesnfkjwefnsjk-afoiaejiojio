//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

struct Cell {
    int x, y;
    char symbol;
};

void generate_maze(int width, int height, struct Cell maze[height][width]) {
    int start_x = rand() % width;
    int start_y = rand() % height;
    maze[start_y][start_x].symbol = 'S';

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            if (i == start_y && j == start_x)
                continue;

            maze[i][j].symbol = '#';
        }
    }

    int visited = 0;

    while (visited < width * height - 1) {
        int x = rand() % height;
        int y = rand() % width;

        if (maze[x][y].symbol == '#') {
            int count = 0;
            int dx[] = {0, 0, -1, 1};
            int dy[] = {-1, 1, 0, 0};

            for (int k = 0; k < 4; k++) {
                int nx = x + dx[k];
                int ny = y + dy[k];

                if (nx >= 0 && nx < height && ny >= 0 && ny < width && maze[nx][ny].symbol == '#') {
                    count++;
                }
            }

            if (count == 1) {
                maze[x][y].symbol = '.';
                visited++;
            }
        }
    }
}

void print_maze(int width, int height, struct Cell maze[height][width]) {
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            printf("%c", maze[i][j].symbol);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    int width, height;
    printf("Enter the maze dimensions (width and height): ");
    scanf("%d %d", &width, &height);

    struct Cell maze[height][width];

    generate_maze(width, height, maze);
    print_maze(width, height, maze);

    return 0;
}