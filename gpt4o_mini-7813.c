//GPT-4o-mini DATASET v1.0 Category: QR code generator ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define QR_VERSION 1
#define QR_SIZE 21
#define QR_MODULES 7

// QR Code encoding parameters
const char *URL_PREFIX = "https://";
const char *QR_VERSION_ERROR = "QR Code version not supported!";
const char *QR_INPUT_ERROR = "Input must be a valid URL starting with https://";
const char *QR_MEMORY_ERROR = "Memory allocation failed!";
const char *QR_OUTPUT_PATH = "qrcode.pbm";

// Structure to hold QR code data
typedef struct {
    uint8_t size;
    uint8_t **modules;
} QRCode;

// Function to create a new QR code structure
QRCode* create_qr_code(uint8_t size) {
    QRCode *qr = (QRCode*)malloc(sizeof(QRCode));
    if (!qr) {
        perror(QR_MEMORY_ERROR);
        exit(EXIT_FAILURE);
    }
    qr->size = size;
    qr->modules = (uint8_t**)malloc(size * sizeof(uint8_t*));
    if (!qr->modules) {
        perror(QR_MEMORY_ERROR);
        free(qr);
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < size; i++) {
        qr->modules[i] = (uint8_t*)calloc(size, sizeof(uint8_t));
        if (!qr->modules[i]) {
            perror(QR_MEMORY_ERROR);
            for (int j = 0; j < i; j++) {
                free(qr->modules[j]);
            }
            free(qr->modules);
            free(qr);
            exit(EXIT_FAILURE);
        }
    }
    return qr;
}

// Function to generate QR code
void generate_qr(QRCode *qr, const char *text) {
    if (strncmp(text, URL_PREFIX, strlen(URL_PREFIX)) != 0) {
        fprintf(stderr, "%s\n", QR_INPUT_ERROR);
        exit(EXIT_FAILURE);
    }
    
    // Simplistically fill the QR code for demonstration purposes
    for (int i = 0; i < qr->size; i++) {
        for (int j = 0; j < qr->size; j++) {
            if ((i + j) % 2 == 0) {
                qr->modules[i][j] = 1; // Black module
            } else {
                qr->modules[i][j] = 0; // White module
            }
        }
    }
}

// Function to save QR code to PBM file
void save_qr_to_file(QRCode *qr) {
    FILE *file = fopen(QR_OUTPUT_PATH, "w");
    if (!file) {
        perror("Failed to open file for writing!");
        exit(EXIT_FAILURE);
    }
    
    fprintf(file, "P1\n%d %d\n", qr->size, qr->size);
    for (int i = 0; i < qr->size; i++) {
        for (int j = 0; j < qr->size; j++) {
            fprintf(file, "%d ", qr->modules[i][j]);
        }
        fprintf(file, "\n");
    }
    fclose(file);
}

// Cleanup function for free allocated memory
void free_qr_code(QRCode *qr) {
    for (int i = 0; i < qr->size; i++) {
        free(qr->modules[i]);
    }
    free(qr->modules);
    free(qr);
}

// Main execution point
int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <url>\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    const char *url = argv[1];
    
    QRCode *qr = create_qr_code(QR_SIZE);
    generate_qr(qr, url);
    save_qr_to_file(qr);
    
    printf("QR Code generated and saved to %s\n", QR_OUTPUT_PATH);
    
    free_qr_code(qr);
    return EXIT_SUCCESS;
}