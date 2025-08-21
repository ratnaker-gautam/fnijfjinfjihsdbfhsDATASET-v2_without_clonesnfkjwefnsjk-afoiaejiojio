//Falcon2-11B DATASET v1.0 Category: Binary Converter ; Style: multi-threaded
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

// Function to convert binary number to decimal
int binaryToDecimal(unsigned long int binaryNum) {
    int decimalNum = 0;
    int i = 0;

    while (binaryNum!= 0) {
        decimalNum += (binaryNum % 10) * pow(2, i);
        binaryNum /= 10;
        i++;
    }

    return decimalNum;
}

// Function to convert decimal number to binary
unsigned long int decimalToBinary(int decimalNum) {
    unsigned long int binaryNum = 0;
    int i = 0;

    while (decimalNum!= 0) {
        binaryNum = (binaryNum << 1) + (decimalNum % 2);
        decimalNum /= 2;
        i++;
    }

    return binaryNum;
}

// Function to print the result
void printResult(int decimalNum) {
    printf("Decimal: %d\n", decimalNum);
}

// Function to print the result
void printResultBinary(unsigned long int binaryNum) {
    printf("Binary: %lu\n", binaryNum);
}

// Main function
int main() {
    // Create two threads
    pthread_t thread1, thread2;

    // Create shared variable to store the input number
    unsigned long int inputNum = 0;

    // Create shared variable to store the result
    int decimalResult = 0;
    unsigned long int binaryResult = 0;

    // Create two threads to perform conversion
    pthread_create(&thread1, NULL, binaryToDecimal, (void*)&inputNum);
    pthread_create(&thread2, NULL, decimalToBinary, (void*)&decimalResult);

    // Wait for the threads to finish their operation
    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);

    // Print the results
    printResult(decimalResult);
    printResultBinary(binaryResult);

    return 0;
}