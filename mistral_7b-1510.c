//MISTRAL-7B DATASET v1.0 Category: Palindrome Checker ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAX_LENGTH 101

typedef struct {
    int row;
    int col;
} Position;

char string[MAX_LENGTH];
bool matrix[MAX_LENGTH][MAX_LENGTH];
bool visited[MAX_LENGTH][MAX_LENGTH];
Position stack[MAX_LENGTH];
int top = 0;

void push(int row, int col) {
    stack[top].row = row;
    stack[top].col = col;
    top++;
}

int pop() {
    return top-- > 0 ? top : -1;
}

void go_left(int row, int col) {
    if (col > 0 && !visited[row][col - 1] && matrix[row][col - 1] == matrix[row][col]) {
        visited[row][col - 1] = true;
        push(row, col - 1);
    }
}

void go_up(int row, int col) {
    if (row > 0 && !visited[row - 1][col] && matrix[row - 1][col] == matrix[row][col]) {
        visited[row - 1][col] = true;
        push(row - 1, col);
    }
}

bool check_palindrome(int start_row, int start_col) {
    if (start_row < 0 || start_col < 0 || start_row >= MAX_LENGTH || start_col >= MAX_LENGTH) {
        return false;
    }

    visited[start_row][start_col] = true;
    push(start_row, start_col);

    while (top >= 0) {
        int current_row = stack[top].row;
        int current_col = stack[top].col;

        go_left(current_row, current_col);
        go_up(current_row, current_col);

        if (top > 0 && stack[top - 1].row == current_row && stack[top - 1].col == current_col) {
            pop();
        } else {
            break;
        }
    }

    return top == 0;
}

int main() {
    int length = 0;
    bool valid_input = false;

    printf("Enter a palindrome string: ");
    fgets(string, sizeof(string), stdin);

    string[strcspn(string, "\n")] = '\0';
    length = strlen(string);

    memset(matrix, false, sizeof(matrix));
    memset(visited, false, sizeof(visited));

    for (int i = 0; i < length; i++) {
        for (int j = i; j < length; j++) {
            matrix[i][j] = matrix[j][i] = string[i] == string[j];
        }
    }

    for (int i = 0; i < length; i++) {
        if (check_palindrome(i, i)) {
            valid_input = true;
            printf("The given string '%s' is a palindrome.\n", string);
            break;
        }
    }

    if (!valid_input) {
        printf("The given string '%s' is not a palindrome.\n", string);
    }

    return 0;
}