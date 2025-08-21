//MISTRAL-7B DATASET v1.0 Category: Graph representation ; Style: Ken Thompson
#define WIDTH 41
#define HEIGHT 21

typedef struct { int x, y; } point;

char maze[HEIGHT][WIDTH];
point stack[HEIGHT * WIDTH / 2];
int top = 0;

void print_maze() {
    int i, j;
    for (i = 0; i < HEIGHT; ++i) {
        for (j = 0; j < WIDTH; ++j)
            putchar(maze[i][j]);
        putchar('\n');
    }
}

void dfs(int x, int y) {
    point current = {x, y};
    maze[x][y] = ' ';
    stack[top++] = current;

    int dx[4] = {-1, 0, 1, 0};
    int dy[4] = {0, 1, 0, -1};

    for (int i = 0; i < 4; ++i) {
        int nx = x + dx[i], ny = y + dy[i];
        if (nx >= 0 && nx < HEIGHT && ny >= 0 && ny < WIDTH && maze[nx][ny] != ' ') {
            dfs(nx, ny);
            maze[x][y] = (maze[nx][ny] == ' ') ? '.' : ' ';
        }
    }
}

int main() {
    int start_x = rand() % HEIGHT, start_y = rand() % WIDTH;
    if (start_x >= 1 && start_x < HEIGHT - 1 && start_y >= 1 && start_y < WIDTH - 1 && maze[start_x][start_y] == '#') {
        maze[start_x][start_y] = 'S';
        dfs(start_x, start_y);
    } else {
        start_x = HEIGHT / 2;
        start_y = WIDTH / 2;
        maze[start_x][start_y] = 'S';
    }

    for (int i = 0; i < HEIGHT; ++i)
        for (int j = 0; j < WIDTH; ++j)
            if (maze[i][j] == '#')
                maze[i][j] = '+';

    print_maze();
    return 0;
}