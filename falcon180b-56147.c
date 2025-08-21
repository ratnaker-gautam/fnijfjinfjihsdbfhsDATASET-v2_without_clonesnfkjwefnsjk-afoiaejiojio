//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

#define MAX_SIZE 100000

// Function to convert binary to decimal
int binaryToDecimal(char* binary) {
    int decimal = 0;
    int power = 0;
    int i = strlen(binary) - 1;
    while (i >= 0) {
        if (binary[i] == '1') {
            decimal += pow(2, power);
        }
        i--;
        power++;
    }
    return decimal;
}

// Function to convert decimal to binary
void decimalToBinary(int decimal, char* binary) {
    int power = 0;
    while (decimal > 0) {
        int remainder = decimal % 2;
        binary[power] = remainder + '0';
        decimal /= 2;
        power++;
    }
    binary[power] = '\0';
    reverse(binary);
}

// Function to reverse a string
void reverse(char* str) {
    int i = 0;
    int j = strlen(str) - 1;
    while (i < j) {
        char temp = str[i];
        str[i] = str[j];
        str[j] = temp;
        i++;
        j--;
    }
}

int main() {
    char binary[MAX_SIZE];
    int decimal;
    int choice;
    do {
        printf("Enter 1 to convert binary to decimal\n");
        printf("Enter 2 to convert decimal to binary\n");
        printf("Enter 3 to exit\n");
        scanf("%d", &choice);
        if (choice == 1) {
            printf("Enter binary number:\n");
            scanf("%s", binary);
            decimal = binaryToDecimal(binary);
            printf("Decimal number: %d\n", decimal);
        } else if (choice == 2) {
            int decimal;
            printf("Enter decimal number:\n");
            scanf("%d", &decimal);
            decimalToBinary(decimal, binary);
            printf("Binary number: %s\n", binary);
        }
    } while (choice!= 3);
    return 0;
}