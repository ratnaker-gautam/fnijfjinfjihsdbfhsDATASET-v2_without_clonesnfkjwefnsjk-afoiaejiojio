//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>

#define SIZE 8

char board[SIZE][SIZE];
char player1 = 'R'; // Romeo
char player2 = 'J'; // Juliet

void initialize_board() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if ((i + j) % 2 == 1) {
                if (i < 3) board[i][j] = player1; // Romeo's pieces
                else if (i > 4) board[i][j] = player2; // Juliet's pieces
                else board[i][j] = '.'; // Empty space
            } else {
                board[i][j] = ' ';
            }
        }
    }
}

void print_board() {
    printf("  0 1 2 3 4 5 6 7\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", i);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int valid_move(int from_x, int from_y, int to_x, int to_y, char player) {
    if (to_x < 0 || to_x >= SIZE || to_y < 0 || to_y >= SIZE)
        return 0;
    if (board[to_x][to_y] != '.')
        return 0;
    
    int direction = (player == player1) ? 1 : -1;
    
    if (from_x + direction == to_x && abs(from_y - to_y) == 1)
        return 1; // Simple move
    
    if (from_x + 2 * direction == to_x && abs(from_y - to_y) == 2) {
        int mid_x = (from_x + to_x) / 2;
        int mid_y = (from_y + to_y) / 2;
        if (board[mid_x][mid_y] == ((player == player1) ? player2 : player1))
            return 1; // Jump move
    }
    
    return 0;
}

void make_move(int from_x, int from_y, int to_x, int to_y) {
    // Move the piece
    board[to_x][to_y] = board[from_x][from_y];
    board[from_x][from_y] = '.';
    
    // Check for a jump
    if (abs(from_x - to_x) == 2) {
        int mid_x = (from_x + to_x) / 2;
        int mid_y = (from_y + to_y) / 2;
        board[mid_x][mid_y] = '.'; // Remove the opponent's piece
    }
}

int check_winner() {
    int count1 = 0, count2 = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == player1) count1++;
            else if (board[i][j] == player2) count2++;
        }
    }
    if (count1 == 0) return 2; // Juliet wins
    if (count2 == 0) return 1; // Romeo wins

    return 0; // No winner yet
}

int main() {
    initialize_board();
    int from_x, from_y, to_x, to_y;
    int current_player = 1; // Start with Romeo
    int winner = 0;

    while (winner == 0) {
        print_board();
        printf("It is %s's turn.\n", current_player == 1 ? "Romeo" : "Juliet");
        printf("Enter move (from_x from_y to_x to_y): ");
        scanf("%d %d %d %d", &from_x, &from_y, &to_x, &to_y);
        
        if (valid_move(from_x, from_y, to_x, to_y, (current_player == 1 ? player1 : player2))) {
            make_move(from_x, from_y, to_x, to_y);
            winner = check_winner();
            current_player = (current_player == 1) ? 2 : 1; // Switch player
        } else {
            printf("Alas! A forbidden move!\n");
        }
    }

    printf("Hark! The game is over! ");
    printf("%s is the victor!\n", winner == 1 ? "Romeo" : "Juliet");
    return 0;
}