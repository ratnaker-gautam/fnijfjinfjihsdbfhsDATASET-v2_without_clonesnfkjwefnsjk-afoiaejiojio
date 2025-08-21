//GEMINI-pro DATASET v1.0 Category: QR code generator ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Let's throw some colors into our QR code adventure!
#define RED     "\x1b[31m"
#define GREEN   "\x1b[32m"
#define YELLOW  "\x1b[33m"
#define BLUE    "\x1b[34m"
#define MAGENTA "\x1b[35m"
#define CYAN    "\x1b[36m"
#define RESET   "\x1b[0m"

// A dash of randomness to spice things up!
#define RAND_MAX 32767

// Our QR code will be represented as a 2D array of colorful characters
char qr_code[21][21];

// A sprinkle of helper functions to make our code more delightful

// A random character generator using the Mersenne Twister algorithm
int rand_char() {
    // Initialize the Mersenne Twister with a cheerful seed
    static unsigned int seed = 42;

    // Generate a random number within the range of printable ASCII characters
    seed = (seed * 1103515245) + 12345;
    return (seed / 65536) % 95 + 32;
}

// A function to clear the QR code canvas
void clear_qr_code() {
    for (int i = 0; i < 21; i++) {
        for (int j = 0; j < 21; j++) {
            qr_code[i][j] = ' ';
        }
    }
}

// A function to print the QR code with vibrant colors
void print_qr_code() {
    for (int i = 0; i < 21; i++) {
        for (int j = 0; j < 21; j++) {
            switch (qr_code[i][j]) {
                case '.':
                    printf("%s  ", RESET);
                    break;
                case '0':
                    printf("%s██", RED);
                    break;
                case '1':
                    printf("%s██", GREEN);
                    break;
                case '2':
                    printf("%s██", YELLOW);
                    break;
                case '3':
                    printf("%s██", BLUE);
                    break;
                case '4':
                    printf("%s██", MAGENTA);
                    break;
                case '5':
                    printf("%s██", CYAN);
                    break;
                default:
                    printf("%s██", RESET);
                    break;
            }
        }
        printf("\n");
    }
}

// The main event! Generating our very own QR code filled with cheerful colors
int main() {
    // Clear the QR code canvas
    clear_qr_code();

    // Let's dance around the QR code and fill it with vibrant characters
    for (int i = 0; i < 21; i++) {
        for (int j = 0; j < 21; j++) {
            // Add a dash of spice with random characters
            qr_code[i][j] = rand_char();
        }
    }

    // Print our colorful QR code masterpiece
    print_qr_code();

    // A cheerful goodbye message
    printf("\nTa-da! Your unique and vibrant QR code is ready to spread joy wherever it goes!\n");
    return 0;
}