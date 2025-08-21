//MISTRAL-7B DATASET v1.0 Category: Pattern printing ; Style: Ken Thompson
#define H 15
#define W 41

char buf[H][W + 2];

void init() {
    int i, j;

    for (i = 0; i < H; i++) {
        for (j = 0; j < W + 2; j++) {
            if (j == 0 || j == W + 1)
                buf[i][j] = '*';
            else if (i == 0 || i == H - 1)
                buf[i][j] = '*';
            else if (j == W / 2 && i < H / 2)
                buf[i][j] = 'O';
            else if (i > H / 2 && i < H / 2 + 5 && j == W / 2 - 2)
                buf[i][j] = 'O';
            else if (i > H / 2 && i < H / 2 + 5 && j > W / 2 && j < W / 2 + 2)
                buf[i][j] = 'O';
            else if (i > H / 2 + 5 && j == W / 2)
                buf[i][j] = ':';
            else
                buf[i][j] = ' ';
        }
    }
}

void print(int i, int j) {
    int x, y;

    for (y = 0; y < H; y++) {
        for (x = 0; x < W; x++) {
            if (x + j < 0 || x + j >= W || y + i < 0 || y + i >= H)
                continue;
            putchar(buf[y + i][x + j]);
        }
        putchar('\n');
    }
}

int main() {
    int i, j;

    init();

    for (i = 0; i < 2; i++) {
        for (j = -W / 2; j <= W / 2; j++) {
            print(i, j);
        }
    }

    return 0;
}