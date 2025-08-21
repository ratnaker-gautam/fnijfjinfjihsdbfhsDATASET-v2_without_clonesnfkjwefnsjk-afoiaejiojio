//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

// Function to convert decimal to binary
void decToBin(int num, char bin[]) {
    int i = 0;
    while (num > 0) {
        bin[i++] = num % 2 + '0';
        num /= 2;
    }
    bin[i] = '\0';
    reverse(bin);
}

// Function to convert binary to decimal
int binToDec(char bin[]) {
    int dec = 0, base = 1;
    int len = strlen(bin) - 1;
    for (int i = len; i >= 0; i--) {
        if (bin[i] == '1') {
            dec += base;
        }
        base *= 2;
    }
    return dec;
}

// Function to reverse a string
void reverse(char str[], int start, int end) {
    while (start < end) {
        char temp = str[start];
        str[start++] = str[end];
        str[end--] = temp;
    }
}

int main() {
    char bin[MAX_SIZE];
    int dec;

    // Get user input
    printf("Enter a decimal number: ");
    scanf("%d", &dec);

    // Convert decimal to binary
    decToBin(dec, bin);

    // Display result
    printf("Binary representation: %s\n", bin);
    printf("Decimal representation: %d\n", binToDec(bin));

    return 0;
}