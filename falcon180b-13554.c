//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_LENGTH 1000

int main() {
    char input[MAX_LENGTH];
    char output[MAX_LENGTH * 2 + 1];
    int i, j, length;
    
    printf("Enter a hexadecimal number: ");
    fgets(input, MAX_LENGTH, stdin);
    
    // Remove newline character
    input[strcspn(input, "\n")] = '\0';
    
    // Check if input is a valid hexadecimal number
    for (i = 0; i < strlen(input); i++) {
        if (!isxdigit(input[i])) {
            printf("Invalid input!\n");
            return 1;
        }
    }
    
    // Convert hexadecimal to decimal
    length = strlen(input);
    for (i = 0, j = 0; i < length; i++) {
        if (isxdigit(input[i])) {
            if (isdigit(input[i])) {
                output[j++] = input[i];
            } else {
                output[j++] = input[i] - 'A' + 10;
            }
        }
    }
    output[j] = '\0';
    
    // Convert decimal to binary
    printf("Decimal equivalent: %s\n", output);
    j = 0;
    while (output[j]!= '\0') {
        printf("%d", output[j] - '0');
        j++;
    }
    printf("\n");
    
    return 0;
}