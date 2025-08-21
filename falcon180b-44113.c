//Falcon-180B DATASET v1.0 Category: Data mining ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define MAX_ROWS 1000
#define MAX_COLS 1000

// Function to generate random matrix
void generate_matrix(int matrix[MAX_ROWS][MAX_COLS]) {
    srand(time(NULL));
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            matrix[i][j] = rand() % 10;
        }
    }
}

// Function to print matrix
void print_matrix(int matrix[MAX_ROWS][MAX_COLS]) {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

// Function to find frequency of each element in matrix
void find_frequency(int matrix[MAX_ROWS][MAX_COLS], int freq[10]) {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            freq[matrix[i][j]]++;
        }
    }
}

// Function to sort frequency array in descending order
void sort_frequency(int freq[10]) {
    for (int i = 0; i < 9; i++) {
        for (int j = i + 1; j < 10; j++) {
            if (freq[i] < freq[j]) {
                int temp = freq[i];
                freq[i] = freq[j];
                freq[j] = temp;
            }
        }
    }
}

// Function to find mode of matrix
int find_mode(int matrix[MAX_ROWS][MAX_COLS], int freq[10]) {
    int mode = 0;
    int max_freq = 0;
    for (int i = 0; i < 10; i++) {
        if (freq[i] > max_freq) {
            max_freq = freq[i];
            mode = i;
        }
    }
    return mode;
}

int main() {
    int matrix[MAX_ROWS][MAX_COLS];
    int freq[10] = {0};
    generate_matrix(matrix);
    print_matrix(matrix);
    find_frequency(matrix, freq);
    sort_frequency(freq);
    int mode = find_mode(matrix, freq);
    printf("Mode: %d\n", mode);
    return 0;
}