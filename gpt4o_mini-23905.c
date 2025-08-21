//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define BOARD_SIZE 8

char board[BOARD_SIZE][BOARD_SIZE];

void initialize_board() {
    const char *initial[8] = {
        "rnbqkbnr",
        "pppppppp",
        "        ",
        "        ",
        "        ",
        "        ",
        "PPPPPPPP",
        "RNBQKBNR"
    };
    
    for (int i = 0; i < BOARD_SIZE; i++) {
        strcpy(board[i], initial[i]);
    }
}

void print_board() {
    printf("  a b c d e f g h\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", BOARD_SIZE - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int is_valid_move(int from_x, int from_y, int to_x, int to_y) {
    // Simplistic validation
    if (to_x < 0 || to_x >= BOARD_SIZE || to_y < 0 || to_y >= BOARD_SIZE)
        return 0; // Out of bounds
    return 1; // Accept moves that are within bounds for this example
}

void make_move(int from_x, int from_y, int to_x, int to_y) {
    board[to_x][to_y] = board[from_x][from_y];
    board[from_x][from_y] = ' ';
}

void ai_move() {
    srand(time(NULL));
    int from_x = rand() % BOARD_SIZE, from_y = rand() % BOARD_SIZE;
    int to_x = rand() % BOARD_SIZE, to_y = rand() % BOARD_SIZE;

    while (!is_valid_move(from_x, from_y, to_x, to_y) || board[from_x][from_y] == ' ') {
        from_x = rand() % BOARD_SIZE;
        from_y = rand() % BOARD_SIZE;
        to_x = rand() % BOARD_SIZE;
        to_y = rand() % BOARD_SIZE;
    }

    printf("AI moves: %c%d to %c%d\n", 'a' + from_y, BOARD_SIZE - from_x, 
                                          'a' + to_y, BOARD_SIZE - to_x);
    make_move(from_x, from_y, to_x, to_y);
}

int main() {
    initialize_board();
    print_board();

    while (1) {
        char command[100];
        printf("Enter your move (e.g., e2 e4): ");
        fgets(command, sizeof(command), stdin);
        
        if (strcmp(command, "exit\n") == 0) break;
        
        int from_x = BOARD_SIZE - (command[1] - '0');
        int from_y = command[0] - 'a';
        int to_x = BOARD_SIZE - (command[4] - '0');
        int to_y = command[3] - 'a';

        if (is_valid_move(from_x, from_y, to_x, to_y) && board[from_x][from_y] != ' ') {
            make_move(from_x, from_y, to_x, to_y);
            print_board();
            ai_move();
            print_board();
        } else {
            printf("Invalid move, try again!\n");
        }
    }

    return 0;
}