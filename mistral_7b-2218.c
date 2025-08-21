//MISTRAL-7B DATASET v1.0 Category: System administration ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

#define BITS 10
#define BUF_SIZE 1024

// Generate random bit sequence of given length
void generate_random_sequence(unsigned char *sequence) {
    time_t t;
    int i;

    srand((unsigned)time(&t));
    for (i = 0; i < BITS; i++) {
        sequence[i] = (rand() % 2) + '0';
    }
}

// Calculate entropy of given sequence
double entropy(unsigned char *sequence, int length) {
    int count[2] = {0};
    int i;
    double sum = 0.0;

    for (i = 0; i < length; i++) {
        if (sequence[i] == '0') {
            count[0]++;
        } else {
            count[1]++;
        }
    }

    sum -= count[0] / (double)length * log2(count[0] / (double)length);
    sum -= count[1] / (double)length * log2(count[1] / (double)length);

    return sum;
}

// Convert binary sequence to decimal number
int binary_to_decimal(unsigned char *sequence, int length) {
    int result = 0;
    int i, power = 0;

    for (i = length - 1; i >= 0; i--) {
        result += (sequence[i] - '0') * pow(2, power);
        power++;
    }

    return result;
}

int main(int argc, char *argv[]) {
    unsigned char random_sequence[BITS];
    double entropy_value;
    int decimal_number;

    if (argc != 2) {
        printf("Usage: %s <output file>\n", argv[0]);
        return -1;
    }

    generate_random_sequence(random_sequence);

    printf("Random binary sequence: ");
    for (int i = 0; i < BITS; i++) {
        printf("%c", random_sequence[i]);
    }
    printf("\n");

    entropy_value = entropy(random_sequence, BITS);
    printf("Entropy: %.12f\n", entropy_value);

    decimal_number = binary_to_decimal(random_sequence, BITS);
    printf("Decimal equivalent: %d\n", decimal_number);

    FILE *output_file = fopen(argv[1], "wb");
    fwrite(random_sequence, sizeof(unsigned char), BITS, output_file);
    fclose(output_file);

    printf("Random binary sequence saved to %s\n", argv[1]);

    return 0;
}