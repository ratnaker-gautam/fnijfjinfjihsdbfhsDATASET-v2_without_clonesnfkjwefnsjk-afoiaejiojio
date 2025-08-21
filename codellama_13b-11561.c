//Code Llama-13B DATASET v1.0 Category: Table Game ; Style: single-threaded
void main() {
    int i, j;
    char player;
    int board[3][3] = {
        {0, 0, 0},
        {0, 0, 0},
        {0, 0, 0}
    };

    printf("Welcome to the Tic Tac Toe game!\n");
    printf("Enter your name: ");
    scanf("%s", &player);

    while (1) {
        display_board(board);
        printf("It's %s's turn\n", player);
        printf("Enter a number between 1 and 9 to place your mark: ");
        scanf("%d", &i);

        if (board[i/3][i%3] != 0) {
            printf("Invalid move!\n");
            continue;
        }

        board[i/3][i%3] = player;

        if (check_win(board)) {
            printf("Congratulations %s, you won!\n", player);
            break;
        }

        if (player == 'X') {
            player = 'O';
        } else {
            player = 'X';
        }
    }

    display_board(board);
}

void display_board(int board[3][3]) {
    int i, j;

    printf(" 1 | 2 | 3\n");
    printf("---------\n");
    for (i = 0; i < 3; i++) {
        printf("%c | %c | %c\n", board[i][0], board[i][1], board[i][2]);
    }
    printf("---------\n");
}

int check_win(int board[3][3]) {
    int i, j;

    for (i = 0; i < 3; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            return 1;
        }
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i]) {
            return 1;
        }
    }
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        return 1;
    }
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        return 1;
    }

    return 0;
}