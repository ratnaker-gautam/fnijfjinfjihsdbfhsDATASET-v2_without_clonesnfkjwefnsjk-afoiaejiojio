//GPT-4o-mini DATASET v1.0 Category: QR code generator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 21
#define VERSION 1 
#define ERROR_CORRECTION_Q 1  // (L, M, Q, H)
#define MAX_DATA_LENGTH 100

void clear_screen() {
    // Clear the terminal screen
    printf("\033[H\033[J");
}

void print_border() {
    for (int i = 0; i < SIZE + 2; i++) putchar('#');
    putchar('\n');
}

void draw_qr_code(char qr[SIZE][SIZE]) {
    clear_screen();
    print_border();
    for (int i = 0; i < SIZE; i++) {
        putchar('#');
        for (int j = 0; j < SIZE; j++) {
            putchar(qr[i][j] == '1' ? '#' : ' ');
        }
        putchar('#');
        putchar('\n');
    }
    print_border();
}

void initialize_qr_code(char qr[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
        qr[i][j] = '0';
        }
    }
}

void add_finder_patterns(char qr[SIZE][SIZE]) {
    for (int i = 0; i < 7; i++) {
        for (int j = 0; j < 7; j++) {
            if ((i == 0 || i == 6 || j == 0 || j == 6) || (i >= 2 && i <= 4 && j >= 2 && j <= 4)) {
                qr[i][j] = '1';
            }
        }
    }

    for (int i = 0; i < 7; i++) {
        qr[i][SIZE - 7 + i] = '1'; // Top-right
        qr[SIZE - 7 + i][i] = '1'; // Bottom-left
    }
}

void add_timing_patterns(char qr[SIZE][SIZE]) {
    for (int i = 8; i < SIZE - 8; i++) {
        qr[6][i] = (i % 2 == 0) ? '1' : '0';
        qr[i][6] = (i % 2 == 0) ? '1' : '0';
    }
}

void add_data(char qr[SIZE][SIZE], const char* data) {
    // Main logic for placing data would go here
    // For simplicity, we're just going to add it in the middle.
    int data_index = 0;
    for (int i = 8; i < 13; i++) {
        for (int j = 8; j < 13; j++) {
            if (data_index < strlen(data)) {
                qr[i][j] = (data[data_index++] % 2 == 0) ? '1' : '0'; // simplistic data encoding
            }
        }
    }
}

int main() {
    char qr[SIZE][SIZE];
    char data[MAX_DATA_LENGTH];

    printf("Welcome to the Retro QR Code Generator!\n");
    printf("Please enter the data to encode (max %d characters): ", MAX_DATA_LENGTH - 1);
    fgets(data, MAX_DATA_LENGTH, stdin);
    
    data[strcspn(data, "\n")] = 0; // Remove newline from input

    initialize_qr_code(qr);
    add_finder_patterns(qr);
    add_timing_patterns(qr);
    add_data(qr, data);

    draw_qr_code(qr);
    
    printf("QR Code generated! %s is encoded in the pattern.\n", data);
    
    return 0;
}