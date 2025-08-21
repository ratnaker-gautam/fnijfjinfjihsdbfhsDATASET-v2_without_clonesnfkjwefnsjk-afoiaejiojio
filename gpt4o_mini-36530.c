//GPT-4o-mini DATASET v1.0 Category: QR code generator ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <stdint.h>

#define QR_CODE_SIZE 21
#define MAX_DATA_LENGTH 255

typedef struct {
    uint8_t data[QR_CODE_SIZE][QR_CODE_SIZE];
} QRCode;

const char *scrambledData = "No one can be trusted! Enter at your own risk!";

void initialize_qr_code(QRCode *qr) {
    memset(qr->data, 0, sizeof(qr->data));
}

void draw_border(QRCode *qr) {
    for (int i = 0; i < QR_CODE_SIZE; i++) {
        qr->data[0][i] = 1; 
        qr->data[QR_CODE_SIZE - 1][i] = 1; 
        qr->data[i][0] = 1; 
        qr->data[i][QR_CODE_SIZE - 1] = 1; 
    }
}

void randomize_data(char *input) {
    for (int i = 0; i < strlen(input); i++) {
        input[i] ^= 0xAA; // Scramble the data to keep it secret
    }
}

void encode_data(QRCode *qr, const char *data) {
    int index = 0;
    for (char *char_ptr = (char*)data; *char_ptr != '\0'; char_ptr++) {
        int ascii_index = *char_ptr % (QR_CODE_SIZE - 2) + 1; // 1-indexed for the QR Code
        int bit_position = index % (QR_CODE_SIZE - 2);
        qr->data[ascii_index][bit_position + 1] = 1;  // Set bit in Qr code matrix
        index++;
        if (index >= MAX_DATA_LENGTH) break; // Prevent overflow
    }
}

void print_qr_code(const QRCode *qr) {
    printf("\nQR Code representation:\n");
    for (int i = 0; i < QR_CODE_SIZE; i++) {
        for (int j = 0; j < QR_CODE_SIZE; j++) {
            printf(qr->data[i][j] ? "█" : " ");
        }
        printf("\n");
    }
}

void generate_qr_code(const char *input) {
    QRCode qr;
    initialize_qr_code(&qr);
    draw_border(&qr);
    
    char clonedData[MAX_DATA_LENGTH];
    strncpy(clonedData, input, sizeof(clonedData));
    randomize_data(clonedData);
    
    encode_data(&qr, clonedData);
    print_qr_code(&qr);
}

int main() {
    char input[MAX_DATA_LENGTH];
    
    printf("Enter data to encode in QR Code (limited to %d characters):\n", MAX_DATA_LENGTH-1);
    fgets(input, sizeof(input), stdin);
    
    input[strcspn(input, "\n")] = 0; // Strip newline character
    
    if (strlen(input) == 0) {
        fprintf(stderr, "No input provided! Proceed with extreme caution...\n");
        return EXIT_FAILURE; // Bail out if no input
    }
    
    printf("Generating QR Code. Beware of the shadows that lurk!\n");
    generate_qr_code(input);
    
    return EXIT_SUCCESS;
}