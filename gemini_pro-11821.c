//GEMINI-pro DATASET v1.0 Category: Encryption ; Style: irregular
#include <stdio.h>
#include <stdlib.h>

// XOR encryption/decryption function
void xor_encrypt(char* data, int key) {
    int i = 0;
    while (data[i] != '\0') {
        data[i] ^= key;
        i++;
    }
}

// 'Zig-zag' encryption algorithm
void zig_zag_encrypt(char* data, int width) {
    char* snake = malloc(sizeof(char) * strlen(data));
    int row = 0, col = 0, dir = 1;

    for (int i = 0; i < strlen(data); i++) {
        snake[row*width + col] = data[i];
        if (dir == 1) {
            if (col < width - 1) {
                col++;
            } else {
                dir = -1;
                row++;
            }
        } else {
            if (row < width - 1) {
                row++;
                col--;
            } else {
                dir = 1;
                col++;
            }
        }
    }

    strcpy(data, snake);
    free(snake);
}

// 'Random shuffle' encryption algorithm
void shuffle_encrypt(char* data) {
    int i, j, r;
    char temp;
    int len = strlen(data);

    for (i = 0; i < len; i++) {
        r = rand() % len;
        temp = data[i];
        data[i] = data[r];
        data[r] = temp;
    }
}

// Main encryption function
void encrypt(char* data, int password) {
    xor_encrypt(data, password);
    zig_zag_encrypt(data, 5);
    shuffle_encrypt(data);
}

int main() {
    // Initialize string data
    char data[] = "The quick brown fox jumps over the lazy dog.";

    // Encrypt data with password 123
    encrypt(data, 123);

    // Print encrypted data
    printf("Encrypted data: %s\n", data);

    // Reverse process for decryption
    shuffle_encrypt(data);
    zig_zag_encrypt(data, 5);
    xor_encrypt(data, 123);

    // Print decrypted data
    printf("Decrypted data: %s\n", data);

    return 0;
}