//GEMINI-pro DATASET v1.0 Category: QR code generator ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

typedef struct {
    uint8_t version;
    uint8_t num_data_modules;
    uint16_t max_data_bytes;
    uint8_t** modules;
    uint8_t mask_pattern;
} QRCode;

uint8_t** qr_modules_init(uint8_t version) {
    uint8_t size;
    if (version < 1 || version > 40) {
        fprintf(stderr, "Invalid QR Code version: %d\n", version);
        exit(1);
    } else if (version >= 1 && version <= 9) {
        size = 21 + 4 * version;
    } else if (version >= 10 && version <= 26) {
        size = 25 + 4 * version;
    } else if (version >= 27 && version <= 40) {
        size = 29 + 4 * version;
    }

    uint8_t** modules = malloc(sizeof(uint8_t*) * size);
    for (int i = 0; i < size; i++) {
        modules[i] = malloc(sizeof(uint8_t) * size);
        for (int j = 0; j < size; j++) {
            modules[i][j] = 0;
        }
    }

    return modules;
}

void qr_modules_free(uint8_t** modules, uint8_t size) {
    for (int i = 0; i < size; i++) {
        free(modules[i]);
    }
    free(modules);
}

QRCode* qr_code_init(uint8_t version){
    QRCode* qr_code = malloc(sizeof(QRCode));
    qr_code->version = version;
    qr_code->num_data_modules = 8*version*version - 25*(version <= 6) - 17* (version >= 7);
    qr_code->max_data_bytes = (version <= 9) ? 4*version + 17 : (version <= 26) ? 16*version + 41 : 48*version + 113;
    qr_code->modules = qr_modules_init(version);

    return qr_code;
}

void qr_code_free(QRCode* qr_code){
    qr_modules_free(qr_code->modules, 21 + 4 * qr_code->version);
    free(qr_code);
}

void print_qr_code(QRCode* qr_code){
    uint8_t size = 21 + 4 * qr_code->version;
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            printf("%c", qr_code->modules[i][j] ? '■' : '□');
        }
        printf("\n");
    }
}

int main(int argc, char** argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s version\n", argv[0]);
        return 1;
    }

    uint8_t version = atoi(argv[1]);
    QRCode* qr_code = qr_code_init(version);
    print_qr_code(qr_code);
    qr_code_free(qr_code);

    return 0;
}