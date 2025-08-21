//GPT-4o-mini DATASET v1.0 Category: Memory Game ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

#define N 4
#define M 4
#define TOTAL_PAIRS (N * M / 2)

char grid[N][M];
int revealed[N][M];

void init();
void shuffle();
void draw();
int choose(int *x, int *y);
int reveal(int x, int y);
int check_match(int x1, int y1, int x2, int y2);
int all_revealed();

int main() {
    init();
    shuffle();
    draw();
    
    int x1, y1, x2, y2;
    while (!all_revealed()) {
        if (choose(&x1, &y1) && choose(&x2, &y2)) {
            if (check_match(x1, y1, x2, y2)) {
                printf("Match!\n");
            } else {
                printf("No match!\n");
                revealed[x1][y1] = 0;
                revealed[x2][y2] = 0;
            }
            draw();
        }
    }
    printf("Congratulations! You've matched all pairs!\n");
    return 0;
}

void init() {
    for (int i = 0; i < N; i++)
        for (int j = 0; j < M; j++)
            revealed[i][j] = 0;
}

void shuffle() {
    char symbols[TOTAL_PAIRS] = {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H'};
    int count = 0;
    for (int i = 0; i < TOTAL_PAIRS; i++)
        for (int j = 0; j < 2; j++)
            grid[count / M][count % M] = symbols[i];
            count++;
    
    srand(time(NULL));
    for (int i = 0; i < N; i++)
        for (int j = 0; j < M; j++) {
            int r1 = rand() % N, c1 = rand() % M;
            int r2 = rand() % N, c2 = rand() % M;
            char temp = grid[i][j];
            grid[i][j] = grid[r1][c1];
            grid[r1][c1] = temp;
        }
}

void draw() {
    printf("\nCurrent Grid:\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            if (revealed[i][j])
                printf(" %c ", grid[i][j]);
            else
                printf(" ? ");
        }
        printf("\n");
    }
}

int choose(int *x, int *y) {
    char input[10];
    int valid = 0;
    while (!valid) {
        printf("Select cell (row column): ");
        fgets(input, sizeof(input), stdin);
        if (sscanf(input, "%d %d", x, y) == 2 && *x >= 0 && *x < N && *y >= 0 && *y < M && !revealed[*x][*y]) {
            revealed[*x][*y] = 1;
            valid = 1;
        } else {
            printf("Invalid selection.\n");
        }
    }
    return valid;
}

int reveal(int x, int y) {
    if (x >= 0 && x < N && y >= 0 && y < M) {
        return revealed[x][y] ? grid[x][y] : -1;
    }
    return -1;
}

int check_match(int x1, int y1, int x2, int y2) {
    return grid[x1][y1] == grid[x2][y2];
}

int all_revealed() {
    for (int i = 0; i < N; i++)
        for (int j = 0; j < M; j++)
            if (!revealed[i][j])
                return 0;
    return 1;
}