//MISTRAL-7B DATASET v1.0 Category: Hexadecimal Converter ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX 100

int main() {
    char dec_str[MAX];
    char hex[MAX][3];
    int dec_num, i, j, k;

    printf("DECIMAL TO HEXADECIMAL CONVERTER\n");
    printf("---------------------------------\n");

    // Accepts a decimal number as input from the user
    printf("Enter a decimal number: ");
    fgets(dec_str, sizeof(dec_str), stdin);

    // Removes the newline character from the input string
    dec_str[strcspn(dec_str, "\n")] = '\0';

    dec_num = atoi(dec_str);

    // Converts the decimal number to its hexadecimal equivalent
    i = 0;
    do {
        hex[i][0] = '0' + dec_num % 16;
        if (hex[i][0] > '9')
            hex[i][0] += 7;
        dec_num /= 16;

        if (dec_num) {
            hex[i][1] = '0' + dec_num % 16;
            if (hex[i][1] > '9')
                hex[i][1] += 7;
            i++;
        }
    } while (dec_num);

    // Display the hexadecimal number to the user
    printf("The hexadecimal equivalent of %s is ", dec_str);

    for (j = i; j--; ) {
        printf("%s", &hex[j][0]);
        if (i > 1 && j != 0)
            printf(":");
    }

    printf("\n");

    return 0;
}