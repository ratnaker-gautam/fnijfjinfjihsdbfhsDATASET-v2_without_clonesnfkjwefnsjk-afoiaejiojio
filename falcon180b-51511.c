//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NUM_SIZE 32

int main(int argc, char *argv[]) {
    char num_str[MAX_NUM_SIZE];
    int num_len;
    int decimal_num;
    int binary_num[MAX_NUM_SIZE];
    int binary_len;
    int i;

    printf("Enter a decimal number: ");
    fgets(num_str, MAX_NUM_SIZE, stdin);
    num_len = strlen(num_str);

    if (num_len == 0) {
        printf("Invalid input.\n");
        return 1;
    }

    if (num_str[0] == '0' && num_len > 1) {
        printf("Invalid input.\n");
        return 1;
    }

    decimal_num = atoi(num_str);

    if (decimal_num == 0) {
        printf("The binary representation of 0 is 0.\n");
    } else {
        binary_len = 0;

        while (decimal_num > 0) {
            binary_num[binary_len++] = decimal_num % 2;
            decimal_num /= 2;
        }

        printf("The binary representation of %d is: ", decimal_num);

        for (i = binary_len - 1; i >= 0; i--) {
            printf("%d", binary_num[i]);
        }

        printf("\n");
    }

    return 0;
}