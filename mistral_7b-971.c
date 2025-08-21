//MISTRAL-7B DATASET v1.0 Category: Pattern printing ; Style: shape shifting
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10
#define SHIFT 2

void print_square(int start, int end) {
    for (int i = start; i <= end; i++) {
        for (int j = start; j <= end; j++) {
            printf("%c", 'A' + i - start);
        }
        printf("\n");
    }
}

void shift_square(char str[]) {
    int len = strlen(str) + SIZE * 2 + 1;
    char new_str[len];

    strcpy(new_str, str);

    for (int i = 0; i < SHIFT; i++) {
        memmove(new_str + i, new_str, strlen(new_str) + 1);
        memmove(new_str, new_str + i, strlen(new_str) - i);
    }

    for (int i = 0; i < SIZE; i++) {
        printf("%s\n", new_str + i * (SIZE + 1));
    }
}

int main() {
    char square[SIZE * (SIZE + 1)];

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j <= SIZE; j++) {
            square[i * (SIZE + 1) + j] = 'A' + j;
        }
    }

    for (int i = 0; i < 3; i++) {
        print_square(0, SIZE - 1);
        sleep(1);
        shift_square(square);
    }

    return 0;
}