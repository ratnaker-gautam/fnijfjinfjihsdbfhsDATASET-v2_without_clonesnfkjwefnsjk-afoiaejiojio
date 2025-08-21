//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: irregular
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LENGTH 1024
#define MAGIC_CHAR '!'

void swap_spaces(char* str) {
    int i, j, k;
    char temp;

    for (i = 0; str[i] != '\0'; i++) {
        if (str[i] == ' ') {
            j = i + 1;
            while (j < strlen(str) && str[j] != ' ') {
                j++;
            }
            k = i + 1;
            while (k < j) {
                temp = str[k];
                str[k] = str[i];
                str[i] = temp;
                k++;
            }
        }
    }
}

void print_string(char* str) {
    int i;

    for (i = 0; str[i] != '\0'; i++) {
        putchar(str[i]);
    }
    putchar('\n');
}

int main() {
    char str[MAX_LENGTH] = "Hello, how are you?";
    char magic[MAX_LENGTH] = "!";

    srand(time(NULL));

    for (int i = 0; i < MAX_LENGTH; i++) {
        if (rand() % 2 == 0) {
            str[i] = magic[rand() % strlen(magic)];
        }
    }

    swap_spaces(str);

    print_string(str);

    return 0;
}