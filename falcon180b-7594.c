//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: Ken Thompson
#include <stdio.h>

// Function to convert decimal to binary
void dec_to_bin(int n) {
    if (n == 0) {
        printf("0");
        return;
    }
    int rem;
    char bin[100];
    int i = 0;
    while (n > 0) {
        rem = n % 2;
        bin[i] = rem + '0';
        i++;
        n = n / 2;
    }
    printf("%s", bin);
}

// Function to convert binary to decimal
void bin_to_dec(char str[]) {
    int i, j, k, n, dec_val = 0;
    n = strlen(str) - 1;
    for (i = n; i >= 0; i--) {
        if (str[i] == '1') {
            dec_val += pow(2, j);
        }
        j++;
    }
    printf("%d", dec_val);
}

// Driver program to test above functions
int main() {
    int choice;
    do {
        printf("\nEnter your choice:\n");
        printf("1. Decimal to Binary\n");
        printf("2. Binary to Decimal\n");
        printf("3. Exit\n");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                int num;
                printf("Enter a decimal number: ");
                scanf("%d", &num);
                dec_to_bin(num);
                printf("\n");
                break;
            case 2:
                char str[100];
                printf("Enter a binary number: ");
                scanf("%s", str);
                bin_to_dec(str);
                printf("\n");
                break;
            case 3:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice!= 3);
    return 0;
}