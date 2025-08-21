//MISTRAL-7B DATASET v1.0 Category: Percolation Simulator ; Style: Dennis Ritchie
#define WIDTH 10
#define HEIGHT 10
#define SITE_EMPTY 0
#define SITE_FULL 1
#define DR 3
#define DC 3

typedef struct { int x, y; } point;

int board[HEIGHT][WIDTH];
point stack[WIDTH * HEIGHT];
int top = 0;

void print_board(void) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++)
            printf(i == 0 ? "%d" : "%2d ", board[i][j]);
        printf("\n");
    }
}

void fill_randomly(void) {
    int i, j;
    for (i = 0; i < HEIGHT; i++)
        for (j = 0; j < WIDTH; j++)
            board[i][j] = SITE_EMPTY;

    while (top < WIDTH * HEIGHT && rand() % 100 < DR) {
        i = rand() % HEIGHT;
        j = rand() % WIDTH;
        board[i][j] = SITE_FULL;
        stack[top++] = (point){j, i};
    }
}

void print_stack(void) {
    int i;
    printf("Stack:\n");
    for (i = 0; i < top; i++)
        printf("(%d, %d)\n", stack[i].x, stack[i].y);
}

int percolates(int x, int y) {
    int i, j, nx[4][2] = {{-1, 0}, {1, 0}, {-1, 1}, {1, 1}};
    int connected = 0;

    if (x < 0 || y < 0 || x >= WIDTH || y >= HEIGHT)
        return 0;

    if (board[y][x] != SITE_FULL)
        return 0;

    board[y][x] = SITE_EMPTY;
    connected = 1;

    for (i = 0; i < 4; i++) {
        x = x + nx[i][0];
        y = y + nx[i][1];
        if (percolates(x, y))
            connected++;
    }

    if (connected > 1)
        printf("Percolation found from (%d, %d)\n", x, y);

    board[y][x] = SITE_FULL;
    return connected;
}

int main() {
    int i, j;

    fill_randomly();
    print_board();

    for (i = 0; i < top; i++) {
        j = percolates(stack[i].x, stack[i].y);
        if (j > 0)
            break;
    }

    if (i == top)
        printf("No percolation found.\n");

    print_stack();

    return 0;
}