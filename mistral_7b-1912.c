//MISTRAL-7B DATASET v1.0 Category: Maze Route Finder ; Style: Cryptic
#define _CRT_SECURE_NO_WARNINGS
#define SZ 25
#define W 5
#define H 5
#define BARRIER 1
#define PATH 0
#define START 2
#define END 3
#define X_START 1
#define Y_START 1
#define X_END 15
#define Y_END 15

typedef struct { int x, y; } point;

int maze[SZ][SZ];
int visited[SZ][SZ];
int stack_top = -1;
point stack[SZ];

void print_maze() {
    int i, j;
    for (i = 0; i < SZ; i++) {
        for (j = 0; j < SZ; j++)
            printf(maze[i][j] == BARRIER ? "##" : maze[i][j] == START ? "S" : maze[i][j] == END ? "E" : "  ");
        printf("\n");
    }
}

void push(int x, int y) {
    stack[++stack_top] = (point){x, y};
}

point pop() {
    point p = stack[stack_top--];
    return p;
}

int is_valid(int x, int y) {
    return x >= 0 && x < SZ && y >= 0 && y < SZ && maze[x][y] != BARRIER;
}

void dfs(int x, int y) {
    int dx[4] = {-1, 1, 1, -1};
    int dy[4] = {-1, -1, 1, 1};
    int i;

    visited[x][y] = 1;
    maze[x][y] = END;
    printf("(%d, %d) \n", x, y);

    for (i = 0; i < 4; i++) {
        int nx = x + dx[i], ny = y + dy[i];
        if (is_valid(nx, ny)) {
            push(nx, ny);
            dfs(nx, ny);
        }
    }
}

int main() {
    int i, j;

    for (i = 0; i < SZ; i++)
        for (j = 0; j < SZ; j++)
            maze[i][j] = BARRIER;

    for (i = X_START; i <= X_END; i += 2)
        for (j = Y_START; j <= Y_END; j += 2)
            maze[i][j] = PATH;

    maze[X_START][Y_START] = START;
    maze[X_END][Y_END] = END;

    print_maze();
    dfs(X_START, Y_START);

    return 0;
}