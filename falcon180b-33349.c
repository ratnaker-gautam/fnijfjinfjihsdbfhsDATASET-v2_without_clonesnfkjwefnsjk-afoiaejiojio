//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LINE_LENGTH 1000
#define MAX_NUM_CHARS 64

char input_buffer[MAX_LINE_LENGTH];
int input_index = 0;

void read_input(void) {
    char c;
    while ((c = fgetc(stdin))!= EOF) {
        if (input_index >= MAX_LINE_LENGTH - 1) {
            printf("Input too long!\n");
            exit(1);
        }
        input_buffer[input_index++] = c;
    }
    input_buffer[input_index] = '\0';
}

void convert_binary(void) {
    int i, j;
    char binary_buffer[MAX_NUM_CHARS + 1];
    binary_buffer[MAX_NUM_CHARS] = '\0';
    for (i = 0; i < strlen(input_buffer); i++) {
        int num = input_buffer[i] - '0';
        if (num < 0 || num > 9) {
            printf("Invalid input!\n");
            exit(1);
        }
        j = 0;
        while (num > 0) {
            binary_buffer[j++] = num % 2 + '0';
            num /= 2;
        }
        for (int k = j - 1; k >= 0; k--) {
            printf("%c", binary_buffer[k]);
        }
        printf(" ");
    }
}

int main(void) {
    printf("Enter a decimal number: ");
    read_input();
    convert_binary();
    return 0;
}