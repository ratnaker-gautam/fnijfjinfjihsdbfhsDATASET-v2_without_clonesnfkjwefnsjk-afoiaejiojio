//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

// Declare a custom data type for scientific constants
typedef union {
    double value;
    struct {
        uint64_t mantissa : 52;
        uint64_t exponent : 11;
        uint64_t sign : 1;
    } bits;
} ScientificConstant;

// Function to convert a double to a scientific constant
ScientificConstant double_to_scientific(double value) {
    ScientificConstant constant;
    constant.value = value;
    return constant;
}

// Function to perform bitwise operations on scientific constants
ScientificConstant bitwise_operations(ScientificConstant a, ScientificConstant b, uint64_t operation) {
    ScientificConstant result;
    switch (operation) {
        case 0: // AND
            result.bits.mantissa = a.bits.mantissa & b.bits.mantissa;
            result.bits.exponent = a.bits.exponent & b.bits.exponent;
            result.bits.sign = a.bits.sign & b.bits.sign;
            break;
        case 1: // OR
            result.bits.mantissa = a.bits.mantissa | b.bits.mantissa;
            result.bits.exponent = a.bits.exponent | b.bits.exponent;
            result.bits.sign = a.bits.sign | b.bits.sign;
            break;
        case 2: // XOR
            result.bits.mantissa = a.bits.mantissa ^ b.bits.mantissa;
            result.bits.exponent = a.bits.exponent ^ b.bits.exponent;
            result.bits.sign = a.bits.sign ^ b.bits.sign;
            break;
        case 3: // NOT
            result.bits.mantissa = ~a.bits.mantissa;
            result.bits.exponent = ~a.bits.exponent;
            result.bits.sign = ~a.bits.sign;
            break;
    }
    return result;
}

// Function to print a scientific constant
void print_scientific(ScientificConstant constant) {
    printf("Value: %f\n", constant.value);
    printf("Mantissa: %016llX\n", constant.bits.mantissa);
    printf("Exponent: %011llX\n", constant.bits.exponent);
    printf("Sign: %llX\n", constant.bits.sign);
}

int main() {
    // Define two scientific constants
    ScientificConstant a = double_to_scientific(123.456);
    ScientificConstant b = double_to_scientific(987.654);

    // Perform bitwise operations on the constants
    ScientificConstant result = bitwise_operations(a, b, 1); // OR operation

    // Print the result
    print_scientific(result);

    return 0;
}