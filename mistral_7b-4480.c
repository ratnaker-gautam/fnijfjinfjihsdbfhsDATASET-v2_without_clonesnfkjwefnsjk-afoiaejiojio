//MISTRAL-7B DATASET v1.0 Category: Sudoku solver ; Style: intelligent
#define SIZE 9

typedef struct {
    int value;
    int is_visited;
} cell;

void print_board(cell board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            printf("%d ", board[i][j].value);
        }
        printf("\n");
    }
}

int valid_move(cell board[SIZE][SIZE], int row, int col, int num) {
    for (int i = 0; i < SIZE; ++i) {
        if (board[row][i].value == num) return 0;
        if (board[i][col].value == num) return 0;
    }

    int box_row = row - row % 3, box_col = col - col % 3;
    for (int i = box_row; i < box_row + 3; ++i) {
        for (int j = box_col; j < box_col + 3; ++j) {
            if (i == row && j == col) continue;
            if (board[i][j].value == num) return 0;
        }
    }

    return 1;
}

void solve_sudoku(cell board[SIZE][SIZE], int row, int col) {
    if (col >= SIZE) {
        ++row;
        col = 0;
    }

    if (row > SIZE) {
        print_board(board);
        exit(0);
    }

    if (board[row][col].value != 0) {
        solve_sudoku(board, row, col + 1);
        return;
    }

    for (int num = 1; num <= SIZE; ++num) {
        if (valid_move(board, row, col, num)) {
            board[row][col].value = num;
            solve_sudoku(board, row, col + 1);
            if (board[row][col].value != num) {
                board[row][col].value = 0;
            }
        }
    }
}

int main() {
    cell board[SIZE][SIZE];

    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            board[i][j].is_visited = 0;
        }
    }

    solve_sudoku(board, 0, 0);

    return 0;
}