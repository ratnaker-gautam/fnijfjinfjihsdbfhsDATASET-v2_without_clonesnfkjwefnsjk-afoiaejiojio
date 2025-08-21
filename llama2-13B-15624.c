//LLAMA2-13B DATASET v1.0 Category: Binary Converter ; Style: optimized
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <inttypes.h>

#define MAX_BUFFER_SIZE 1024

// Function to convert binary to decimal
uint64_t binary_to_decimal(const uint8_t *bin, size_t len) {
    uint64_t result = 0;
    for (size_t i = 0; i < len; i++) {
        result *= 2;
        result += (uint64_t)bin[i] - '0';
    }
    return result;
}

// Function to convert decimal to binary
void decimal_to_binary(uint64_t num, uint8_t *bin, size_t len) {
    size_t i = 0;
    do {
        bin[i] = (num % 2) ? '1' : '0';
        num /= 2;
        i++;
    } while (num > 0 && i < len);
    bin[i] = 0;
}

int main() {
    // Test cases
    uint8_t bin1[] = {1, 0, 1, 1, 0, 1, 1, 0};
    uint8_t bin2[] = {1, 1, 1, 0, 1, 0, 1, 1};
    uint8_t bin3[] = {0, 1, 1, 1, 0, 1, 1, 0};
    uint64_t num1 = binary_to_decimal(bin1, sizeof(bin1) / sizeof(bin1[0]));
    uint64_t num2 = binary_to_decimal(bin2, sizeof(bin2) / sizeof(bin2[0]));
    uint64_t num3 = binary_to_decimal(bin3, sizeof(bin3) / sizeof(bin3[0]));

    // Print test cases and their conversions
    printf("Test Cases:\n");
    printf("1. %s (%llu)\n", bin1, num1);
    printf("2. %s (%llu)\n", bin2, num2);
    printf("3. %s (%llu)\n", bin3, num3);

    // Read input binary string from user
    uint8_t input_bin[MAX_BUFFER_SIZE];
    size_t input_len = 0;
    printf("Enter a binary string: ");
    fgets(input_bin, MAX_BUFFER_SIZE, stdin);
    input_len = strcspn(input_bin, "\n");

    // Convert input binary string to decimal
    uint64_t input_num = binary_to_decimal(input_bin, input_len);

    // Convert input decimal number to binary
    uint8_t output_bin[MAX_BUFFER_SIZE];
    decimal_to_binary(input_num, output_bin, MAX_BUFFER_SIZE);

    // Print input binary string and its conversion
    printf("Input Binary String: %s\n", input_bin);
    printf("Decimal Value: %llu\n", input_num);
    printf("Binary Conversion: %s\n", output_bin);

    return 0;
}