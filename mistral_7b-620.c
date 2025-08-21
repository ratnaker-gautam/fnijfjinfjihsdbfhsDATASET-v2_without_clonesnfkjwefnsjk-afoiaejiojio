//MISTRAL-7B DATASET v1.0 Category: Game ; Style: Donald Knuth
#define WIDTH 25
#define HEIGHT 25

typedef struct {
    int x, y;
} point;

typedef struct {
    int visited[WIDTH][HEIGHT];
    point stack[WIDTH * HEIGHT];
    int top;
} maze;

void dfs(maze *maze, int x, int y) {
    maze->visited[x][y] = 1;
    point current = {x, y};
    maze->stack[maze->top++] = current;

    int dx[4] = {-1, 0, 1, 0};
    int dy[4] = {0, 1, 0, -1};

    for (int i = 0; i < 4; i++) {
        int nx = current.x + dx[i], ny = current.y + dy[i];

        if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT && !maze->visited[nx][ny]) {
            maze->stack[maze->top++] = (point){nx, ny};
            maze->visited[nx][ny] = 1;
            dfs(maze, nx, ny);
        }
    }
}

int main() {
    maze maze;
    maze.top = 0;

    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            if (x % 2 == 0 && y % 2 == 0) {
                maze.visited[x][y] = 1;
            } else {
                maze.visited[x][y] = 0;
            }
        }
    }

    dfs(&maze, 1, 1);

    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            if (!maze.visited[x][y]) {
                printf("##");
            } else {
                printf(" . ");
            }
        }
        printf("\n");
    }

    return 0;
}