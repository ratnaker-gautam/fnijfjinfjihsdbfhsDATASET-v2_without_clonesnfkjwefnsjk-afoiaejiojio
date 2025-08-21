//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

// Function to convert decimal to hexadecimal
void dec2hex(int decimal, char hex[]) {
    int i = 0;
    char hex_digit[16] = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9', 'A', 'B', 'C', 'D', 'E', 'F'};
    while (decimal!= 0) {
        hex[i++] = hex_digit[decimal % 16];
        decimal /= 16;
    }
    hex[i] = '\0';
    reverse(hex, i - 1);
}

// Function to reverse a string
void reverse(char str[], int start, int end) {
    char temp;
    while (start < end) {
        temp = *(str + start);
        *(str + start) = *(str + end);
        *(str + end) = temp;
        start++;
        end--;
    }
}

// Function to check if input is valid hexadecimal
int is_hex(char str[]) {
    int i = 0;
    while (str[i]!= '\0') {
        if (str[i] < '0' || str[i] > '9' && str[i] < 'A' || str[i] > 'F' && str[i] < 'a' || str[i] > 'f') {
            return 0;
        }
        i++;
    }
    return 1;
}

int main() {
    char hex[MAX_SIZE] = {'\0'};
    char input[MAX_SIZE] = {'\0'};
    int decimal = 0;
    int choice;
    int length = 0;

    do {
        printf("Enter a decimal number (or type 'exit' to quit): ");
        scanf("%s", input);
        length = strlen(input);

        if (strcmp(input, "exit") == 0) {
            break;
        }

        decimal = atoi(input);
        dec2hex(decimal, hex);

        printf("Hexadecimal representation: ");
        for (int i = 0; i < strlen(hex); i++) {
            printf("%c", hex[i]);
        }
        printf("\n");

        printf("Enter 1 to continue or any other key to exit: ");
        scanf("%d", &choice);

    } while (choice == 1);

    return 0;
}