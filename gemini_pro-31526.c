//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <stdbool.h>
 #define TURN 16

typedef struct {
    char board[9];
    int score;
} Pos;

char human = 'X';
char cpu = 'O';
char board[9];
char buffer[9];
int lastMove;
int win[8][3] = {
    {0, 1, 2}, {3, 4, 5}, {6, 7, 8}, {0, 3, 6}, {1, 4, 7}, {2, 5, 8}, {0, 4, 8}, {2, 4, 6}
};
int lose[8][4] = {
    {0, 1, 2, 3}, {1, 2, 3, 4}, {0, 3, 6, 7}, {3, 6, 7, 8}, {2, 5, 8, 7}, {5, 8, 7, 6}, {0, 4, 8, 5}, {2, 4, 6, 3}
};

bool isWin(char a, char b, char c) {
    return (a == b) && (b == c) && (a != ' ');
}
int eval(Pos *pos) {
    for (int i = 0; i < 8; i++) {
        if (isWin(pos->board[win[i][0]], pos->board[win[i][1]], pos->board[win[i][2]])) {
            if (pos->board[win[i][0]] == human) return +1;
            else if (pos->board[win[i][0]] == cpu) return -1;
        }
    }
    return pos->score;
}
void minimax(Pos *pos, int depth, int alpha, int beta, char player) {
    int score = eval(pos);
    if (score == +1 || score == -1 || depth == 0) {
        pos->score = score;
        return;
    }
    char opposite = (player == human) ? cpu : human;
    if (player == human) {
        for (int i = 0; i < 9; i++) {
            if (pos->board[i] == ' ') {
                Pos newPos;
                memcpy(&newPos, pos, sizeof(Pos));
                newPos.board[i] = player;
                minimax(&newPos, depth - 1, alpha, beta, opposite);
                if (newPos.score > alpha) {
                    alpha = newPos.score;
                    lastMove = i;
                }
                if (alpha >= beta) break;
            }
        }
        pos->score = alpha;
    } else {
        for (int i = 0; i < 9; i++) {
            if (pos->board[i] == ' ') {
                Pos newPos;
                memcpy(&newPos, pos, sizeof(Pos));
                newPos.board[i] = player;
                minimax(&newPos, depth - 1, alpha, beta, opposite);
                if (newPos.score < beta) {
                    beta = newPos.score;
                    lastMove = i;
                }
                if (alpha >= beta) break;
            }
        }
        pos->score = beta;
    }
}
void printBoard() {
    for (int i = 0; i < 9; i++) {
        if ((i + 1) % 3 == 0) printf("%c\n", board[i]);
        else printf("%c ", board[i]);
    }
}
void initBoard() {
    for (int i = 0; i < 9; i++) board[i] = ' ';
}
int askHumanMove() {
    int move;
    while (1) {
        printf("Enter your move (1-9): ");
        scanf("%d", &move);
        if (move >= 1 && move <= 9 && board[move - 1] == ' ') break;
        else printf("Invalid move, try again.\n");
    }
    return move - 1;
}
int playCPU() {
    Pos pos;
    memcpy(&pos.board, board, sizeof(board));
    pos.score = 0;
    minimax(&pos, TURN, -2, +2, cpu);
    return lastMove;
}
int checkWin() {
    for (int i = 0; i < 8; i++) {
        if (isWin(board[win[i][0]], board[win[i][1]], board[win[i][2]])) {
            return (board[win[i][0]] == human) ? +1 : -1; //won or lost
        }
    }
    for (int i = 0; i < 9; i++) { //draw
        if (board[i] == ' ') return 0;
    }
    return 2; //tie
}
int main() {
    time_t t;
    srand(time(&t));
    initBoard();
    int gameOver = 0;
    int turn = (rand() % 2) ? human : cpu; //randomly choose who starts
    printf("Tic Tac Toe AI by Donald Knuth\n");
    printf("You are playing as %c, CPU is %c\n", human, cpu);
    while (!gameOver) {
        if (turn == human) {
            printBoard();
            int move = askHumanMove();
            board[move] = human;
            gameOver = checkWin();
        } else {
            int move = playCPU();
            board[move] = cpu;
            gameOver = checkWin();
        }
        turn = (turn == human) ? cpu : human;
    }
    printBoard();
    if (gameOver == +1) printf("You win!\n");
    else if (gameOver == -1) printf("You lose!\n");
    else printf("Tie!\n");
    return 0;
}