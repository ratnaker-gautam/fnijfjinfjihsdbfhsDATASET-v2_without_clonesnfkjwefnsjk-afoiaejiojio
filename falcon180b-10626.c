//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

// Function to convert binary to decimal
int binaryToDecimal(char binary[]) {
    int decimal = 0, i = 0;
    while(binary[i]) {
        if(binary[i] == '1') {
            decimal += pow(2, strlen(binary) - i - 1);
        }
        i++;
    }
    return decimal;
}

// Function to convert decimal to binary
void decimalToBinary(int decimal, char binary[]) {
    int i = 0;
    while(decimal > 0) {
        if(decimal & 1) {
            binary[i] = '1';
        } else {
            binary[i] = '0';
        }
        decimal >>= 1;
        i++;
    }
    binary[i] = '\0';
    reverse(binary, i);
}

// Function to reverse a string
void reverse(char str[], int len) {
    char temp;
    for(int i = 0; i < len / 2; i++) {
        temp = str[i];
        str[i] = str[len - i - 1];
        str[len - i - 1] = temp;
    }
}

int main() {
    char binary[1000], decimal[1000];
    int choice, decimalValue;
    printf("Binary to Decimal Converter\n");
    printf("1. Binary to Decimal\n");
    printf("2. Decimal to Binary\n");
    printf("3. Exit\n");
    while(1) {
        printf("\nEnter your choice: ");
        scanf("%d", &choice);
        switch(choice) {
            case 1:
                printf("Enter binary number: ");
                scanf("%s", binary);
                decimalValue = binaryToDecimal(binary);
                printf("Decimal value: %d\n", decimalValue);
                break;
            case 2:
                printf("Enter decimal number: ");
                scanf("%d", &decimalValue);
                strcpy(binary, "");
                decimalToBinary(decimalValue, binary);
                printf("Binary value: %s\n", binary);
                break;
            case 3:
                printf("Exiting program...\n");
                exit(0);
            default:
                printf("Invalid choice!\n");
        }
    }
    return 0;
}