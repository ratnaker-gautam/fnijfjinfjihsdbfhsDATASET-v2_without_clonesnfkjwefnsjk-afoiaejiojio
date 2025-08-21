//GPT-4o-mini DATASET v1.0 Category: QR code generator ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

// QR Code version parameters (for 21x21 QR code)
#define QR_SIZE 21
#define QR_DATA_SIZE 25

// QR Code character encoding size for numeric
#define NUMERIC_CHAR_LIMIT 10

// QR Code version descriptor
const char *qr_version = "QR Code Version 1";

void initialize_qr(int qr[QR_SIZE][QR_SIZE]) {
    for (int i = 0; i < QR_SIZE; i++)
        for (int j = 0; j < QR_SIZE; j++)
            qr[i][j] = 0; // Initialize QR to blank
}

void draw_timing_patterns(int qr[QR_SIZE][QR_SIZE]) {
    for (int i = 8; i < QR_SIZE - 8; i++) {
        // Horizontal pattern
        qr[6][i] = (i % 2); // Alternating black and white
        // Vertical pattern
        qr[i][6] = (i % 2);
    }
}

void place_finder_patterns(int qr[QR_SIZE][QR_SIZE]) {
    int finder_pos[3] = {0, QR_SIZE - 7, 7};

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            for (int x = 0; x < 7; x++) {
                for (int y = 0; y < 7; y++) {
                    if (x == 0 || x == 6 || y == 0 || y == 6 || (x >= 2 && x <= 4 && y >= 2 && y <= 4)) {
                        qr[finder_pos[i] + x][finder_pos[i] + j] = 1; // Black pixels
                    } else {
                        qr[finder_pos[i] + x][finder_pos[i] + j] = 0; // White pixels
                    }
                }
            }
        }
    }
}

int get_bit_length(const char *data) {
    return (int)strlen(data);
}

void encode_data(const char *data, int encoded_data[QR_DATA_SIZE]) {
    int length = get_bit_length(data);
    encoded_data[0] = length; // Store the length as the first byte
    for (int i = 0; i < length && i < QR_DATA_SIZE - 1; i++) {
        encoded_data[i + 1] = data[i] - '0'; // Encode as numeric
    }
}

void place_data(int qr[QR_SIZE][QR_SIZE], int data[QR_DATA_SIZE]) {
    int pos = 0;

    for (int col = QR_SIZE - 1; col > 0; col -= 2) {
        for (int row = 0; row < QR_SIZE; row++) {
            for (int i = 0; i < 2; i++) {
                if(qr[row][col - i] == 0) {
                    qr[row][col - i] = (pos < QR_DATA_SIZE) ? data[pos++] : 0;
                }
            }
            row++; // Skip one row to alternate the vertical fill
        }
    }
}

void print_qr(int qr[QR_SIZE][QR_SIZE]) {
    for (int i = 0; i < QR_SIZE; i++) {
        for (int j = 0; j < QR_SIZE; j++) {
            if (qr[i][j] == 1) {
                printf("██");  // Print black square
            } else {
                printf("  ");  // Print white square
            }
        }
        printf("\n");
    }
}

int main() {
    int qr[QR_SIZE][QR_SIZE];
    initialize_qr(qr);
    
    printf("Welcome to the QR Code Generator! Let's create a unique code for you.\n");

    char data[NUMERIC_CHAR_LIMIT];
    printf("Please enter a numeric string (max 10 digits): ");
    fgets(data, sizeof(data), stdin);
    data[strcspn(data, "\n")] = 0; // Remove new line character

    //Limiting input size
    if (get_bit_length(data) > NUMERIC_CHAR_LIMIT) {
        printf("Input exceeds the limit of %d digits.\n", NUMERIC_CHAR_LIMIT);
        return 1;
    }

    draw_timing_patterns(qr);
    place_finder_patterns(qr);

    // Declare an array for encoded data based on input length
    int encoded_data[QR_DATA_SIZE] = {0};
    encode_data(data, encoded_data);

    printf("Encoded data length: %d\n", encoded_data[0]);
    place_data(qr, encoded_data);

    printf("\nHere is your generated QR Code:\n");
    print_qr(qr);

    return 0;
}