//Gemma-7B DATASET v1.0 Category: Sudoku solver ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>

#define MAX 9

typedef struct Node {
    int data;
    struct Node* next;
} Node;

typedef struct Puzzle {
    int board[MAX][MAX];
    Node* head;
} Puzzle;

void initialize(Puzzle* p) {
    p->head = NULL;
    for (int r = 0; r < MAX; r++) {
        for (int c = 0; c < MAX; c++) {
            p->board[r][c] = 0;
        }
    }
}

void insert(Puzzle* p, int data) {
    Node* newNode = malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = p->head;
    p->head = newNode;
}

int solve(Puzzle* p) {
    if (p->head == NULL) {
        return 0;
    }

    Node* current = p->head;
    while (current) {
        int row = current->data / MAX;
        int col = current->data % MAX;
        if (p->board[row][col] != 0) {
            current = current->next;
            continue;
        }

        for (int r = 0; r < MAX; r++) {
            for (int c = 0; c < MAX; c++) {
                if (p->board[r][c] == 0 && row != r && col != c) {
                    p->board[r][c] = current->data;
                    if (solve(p) == 1) {
                        return 1;
                    } else {
                        p->board[r][c] = 0;
                    }
                }
            }
        }

        current = current->next;
    }

    return 0;
}

int main() {
    Puzzle puzzle;
    initialize(&puzzle);

    insert(&puzzle, 5);
    insert(&puzzle, 3);
    insert(&puzzle, 0);
    insert(&puzzle, 0);
    insert(&puzzle, 0);

    insert(&puzzle, 6);
    insert(&puzzle, 0);
    insert(&puzzle, 0);
    insert(&puzzle, 0);
    insert(&puzzle, 0);

    insert(&puzzle, 0);
    insert(&puzzle, 9);
    insert(&puzzle, 1);
    insert(&puzzle, 0);
    insert(&puzzle, 0);

    if (solve(&puzzle) == 1) {
        printf("Solution:\n");
        for (int r = 0; r < MAX; r++) {
            for (int c = 0; c < MAX; c++) {
                printf("%d ", puzzle.board[r][c]);
            }
            printf("\n");
        }
    } else {
        printf("No solution found.\n");
    }

    return 0;
}