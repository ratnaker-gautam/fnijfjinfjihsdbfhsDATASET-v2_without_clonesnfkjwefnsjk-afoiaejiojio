//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>

// Function to convert decimal to binary
void dec_to_bin(int n) {
    int bin_num[32]; // Binary number
    int i = 0, j = 0;

    while (n!= 0) {
        bin_num[i++] = n % 2;
        n /= 2;
    }

    for (i--; i >= 0; i--) {
        printf("%d", bin_num[i]);
    }
}

// Function to convert binary to decimal
int bin_to_dec(char* str) {
    int dec_num = 0, base = 1, len = strlen(str);

    for (int i = len - 1; i >= 0; i--) {
        if (str[i] == '1') {
            dec_num += base;
        }
        base *= 2;
    }

    return dec_num;
}

int main() {
    char choice;

    do {
        printf("\nEnter your choice:\n");
        printf("1. Decimal to Binary\n");
        printf("2. Binary to Decimal\n");
        printf("3. Exit\n");
        scanf("%c", &choice);

        switch (choice) {
        case '1':
            int num;
            printf("\nEnter a decimal number: ");
            scanf("%d", &num);
            dec_to_bin(num);
            break;

        case '2':
            char bin_str[33];
            printf("\nEnter a binary number: ");
            scanf("%s", bin_str);
            printf("\nThe decimal equivalent is: %d\n", bin_to_dec(bin_str));
            break;

        case '3':
            printf("\nExiting...\n");
            break;

        default:
            printf("\nInvalid choice! Please try again.\n");
        }
    } while (choice!= '3');

    return 0;
}