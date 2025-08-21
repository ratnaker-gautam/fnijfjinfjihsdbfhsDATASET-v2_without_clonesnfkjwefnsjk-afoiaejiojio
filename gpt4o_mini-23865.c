//GPT-4o-mini DATASET v1.0 Category: QR code generator ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define QR_SIZE 21 // QR Code version 1
#define MAX_DATA_LENGTH 100
#define ENCODE_MODE 1 // 1: Alphanumeric, 2: Numeric, 3: Byte

// Function Declarations
void generate_qr_code(char *data, int qr_code[QR_SIZE][QR_SIZE]);
void print_qr_code(int qr_code[QR_SIZE][QR_SIZE]);
void add_format_information(int qr_code[QR_SIZE][QR_SIZE]);
void add_data_to_qr(char *data, int qr_code[QR_SIZE][QR_SIZE]);
void fill_qr_code(int qr_code[QR_SIZE][QR_SIZE]);
void add_timing_patterns(int qr_code[QR_SIZE][QR_SIZE]);
void add_finder_patterns(int qr_code[QR_SIZE][QR_SIZE]);
int alphanumeric_value(char c);
void str_to_upper(char *str);

// Main Function
int main() {
    char data[MAX_DATA_LENGTH];
    int qr_code[QR_SIZE][QR_SIZE] = {0};

    printf("Welcome to the QR Code Generator!\n");
    printf("Enter the data to encode (max 100 characters): ");
    fgets(data, MAX_DATA_LENGTH, stdin);
    data[strcspn(data, "\n")] = 0; // Remove newline character

    str_to_upper(data); // Convert data to upper case for Alphanumeric mode
    generate_qr_code(data, qr_code);
    print_qr_code(qr_code);

    return 0;
}

// Function to generate QR code
void generate_qr_code(char *data, int qr_code[QR_SIZE][QR_SIZE]) {
    fill_qr_code(qr_code);
    add_finder_patterns(qr_code);
    add_timing_patterns(qr_code);
    add_data_to_qr(data, qr_code);
    add_format_information(qr_code);
}

// Function to fill the QR code with initial values
void fill_qr_code(int qr_code[QR_SIZE][QR_SIZE]) {
    for (int i = 0; i < QR_SIZE; i++) {
        for (int j = 0; j < QR_SIZE; j++) {
            qr_code[i][j] = -1; // Flag unoccupied modules
        }
    }
}

// Function to add timing patterns
void add_timing_patterns(int qr_code[QR_SIZE][QR_SIZE]) {
    for (int i = 8; i < QR_SIZE - 8; i++) {
        qr_code[i][6] = (i % 2 == 0) ? 1 : 0; // Vertical timing pattern
        qr_code[6][i] = (i % 2 == 0) ? 1 : 0; // Horizontal timing pattern
    }
}

// Function to add finder patterns in three corners
void add_finder_patterns(int qr_code[QR_SIZE][QR_SIZE]) {
    for (int i = 0; i < 7; i++) {
        for (int j = 0; j < 7; j++) {
            // Finder pattern at top-left
            if ((i == 0 || i == 6 || j == 0 || j == 6) || (i >= 2 && i <= 4 && j >= 2 && j <= 4)) 
                qr_code[i][j] = 1;
            else 
                qr_code[i][j] = 0;

            // Copying to the other corners
            if (j < 7) {
                qr_code[i][QR_SIZE - j - 1] = qr_code[i][j]; // Top-right corner
                qr_code[QR_SIZE - i - 1][j] = qr_code[i][j]; // Bottom-left corner
                qr_code[QR_SIZE - i - 1][QR_SIZE - j - 1] = qr_code[i][j]; // Bottom-right corner
            }
        }
    }
}

// Function to add format information (simple for demonstration)
void add_format_information(int qr_code[QR_SIZE][QR_SIZE]) {
    // Adding simple format information at the side
    for (int i = 0; i < 9; i++) {
        qr_code[8][i] = (i % 2 == 0) ? 1 : 0; // Arbitrary pattern
        qr_code[i][8] = (i % 2 == 0) ? 1 : 0; // Arbitrary pattern
    }
}

// Function to convert strings to uppercase
void str_to_upper(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = toupper(str[i]);
    }
}

// Function to add data to the QR code (very simplified)
void add_data_to_qr(char *data, int qr_code[QR_SIZE][QR_SIZE]) {
    int i = 0, j = QR_SIZE - 1; // Start filling QR code from bottom
    for (int n = 0; n < strlen(data); n++) {
        int val = alphanumeric_value(data[n]);
        if (val != -1) {
            qr_code[i][j] = val;
            j--;
            if (j < 0) {
                j = QR_SIZE - 1; // Move to next column
                i++;
                if (i >= QR_SIZE) break; // No more space
            }
        }
    }
}

// Function to convert alphanumeric characters to their corresponding value
int alphanumeric_value(char c) {
    if (c >= '0' && c <= '9') return c - '0'; // 0-9 : 0-9
    if (c >= 'A' && c <= 'Z') return c - 'A' + 10; // A-Z : 10-35
    switch (c) {
        case ' ': return 36; // Space
        case '$': return 37; // Dollar
        case '%': return 38; // Percent
        case '*': return 39; // Asterisk
        case '+': return 40; // Plus
        case '-': return 41; // Minus
        case '.': return 42; // Dot
        case '/': return 43; // Slash
        case ':': return 44; // Colon
        default: return -1; // Invalid character
    }
}

// Function to print the QR code on console
void print_qr_code(int qr_code[QR_SIZE][QR_SIZE]) {
    printf("\nGenerated QR code:\n");
    for (int i = 0; i < QR_SIZE; i++) {
        for (int j = 0; j < QR_SIZE; j++) {
            if (qr_code[i][j] == -1) 
                printf("  "); // Empty module
            else 
                printf("%s ", (qr_code[i][j] == 1) ? "[]" : "  "); // Filled or unfilled module
        }
        printf("\n");
    }
}