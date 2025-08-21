//Falcon-180B DATASET v1.0 Category: QR code generator ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define QR_SIZE 21
#define QR_MARGIN 4

// Function to generate a random string of given length
char *generate_random_string(int length) {
    char *random_string = malloc(length + 1);
    if (random_string == NULL) {
        printf("Error: Failed to allocate memory.\n");
        exit(1);
    }

    srand(time(NULL));
    for (int i = 0; i < length; i++) {
        random_string[i] = rand() % 26 + 'a';
    }
    random_string[length] = '\0';

    return random_string;
}

// Function to print a QR code
void print_qr_code(char *data) {
    for (int i = 0; i < QR_SIZE; i++) {
        for (int j = 0; j < QR_SIZE; j++) {
            if (data[i] == '1') {
                printf("  %c ", 219);
            } else {
                printf("  %c ", 32);
            }
        }
        printf("\n");
    }
}

int main() {
    // Generate random data
    char *data = generate_random_string(QR_SIZE * QR_SIZE);

    // Print QR code
    printf("+----+----+\n");
    for (int i = 0; i < QR_SIZE; i++) {
        printf("|   ");
        for (int j = 0; j < QR_SIZE; j++) {
            if (data[i * QR_SIZE + j] == '1') {
                printf("  %c ", 219);
            } else {
                printf("  %c ", 32);
            }
        }
        printf("|\n");
    }
    printf("+----+----+\n");

    free(data);

    return 0;
}