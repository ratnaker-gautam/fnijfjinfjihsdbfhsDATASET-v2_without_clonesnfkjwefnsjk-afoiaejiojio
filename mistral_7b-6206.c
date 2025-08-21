//MISTRAL-7B DATASET v1.0 Category: Game of Life ; Style: statistical
#define WIDTH 64
#define HEIGHT 64
#define RANDOM 100

typedef struct {
    int x, y;
} Point;

Point randomPoint() {
    Point p;
    p.x = rand() % WIDTH;
    p.y = rand() % HEIGHT;
    return p;
}

int board[HEIGHT][WIDTH];

void setup() {
    int i, j, count;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            board[i][j] = RANDOM & 1;
        }
    }

    count = 0;
    while (count < RANDOM) {
        Point p = randomPoint();
        if (board[p.y][p.x] == 0) {
            board[p.y][p.x] = 1;
            count++;
        }
    }
}

void printBoard() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%d", board[i][j]);
        }
        printf("\n");
    }
}

int neighbors(int x, int y) {
    int sum = 0;
    int i, j;

    for (i = y - 1; i <= y + 1; i++) {
        for (j = x - 1; j <= x + 1; j++) {
            if (i == y && j == x) continue;
            if (i < 0 || i >= HEIGHT || j < 0 || j >= WIDTH) continue;
            sum += board[i][j];
        }
    }

    return sum;
}

void nextGeneration() {
    int newBoard[HEIGHT][WIDTH];
    int i, j;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            newBoard[i][j] = board[i][j];
        }
    }

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            int n = neighbors(j, i);
            if (board[i][j] == 1) {
                if (n < 2 || n > 3) newBoard[i][j] = 0;
            } else {
                if (n == 3) newBoard[i][j] = 1;
            }
        }
    }

    memcpy(board, newBoard, sizeof(newBoard));
}

int main() {
    int generations = 5;

    setup();
    printBoard();

    for (int i = 0; i < generations; i++) {
        nextGeneration();
        printBoard();
        sleep(1);
    }

    return 0;
}