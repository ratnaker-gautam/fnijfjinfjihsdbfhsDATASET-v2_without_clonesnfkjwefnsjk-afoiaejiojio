//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: genius
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

#define MAX_LENGTH 1024

void swap_spaces(char *str) {
    int i, j, k;
    char temp;

    for (i = 0; i < strlen(str); i++) {
        if (str[i] == ' ') {
            j = i;
            while (j < strlen(str) && str[j] != ' ') {
                j++;
            }
            k = i;
            while (k < j) {
                temp = str[k];
                str[k] = str[j];
                str[j] = temp;
                k++;
            }
        }
    }
}

int main() {
    char str[] = "Hello   World! How   are   you?";
    int len = strlen(str);

    printf("Original string: %s\n", str);

    // Swap all spaces with nothing
    swap_spaces(str);
    printf("Swapped string: %s\n", str);

    // Swap all spaces with '!'
    for (int i = 0; i < len; i++) {
        if (str[i] == ' ') {
            str[i] = '!';
        }
    }
    printf("Swapped string with '!': %s\n", str);

    // Reverse all words
    for (int i = 0; i < len; i++) {
        if (isalpha(str[i])) {
            int j = i;
            while (j < len && isalpha(str[j])) {
                j++;
            }
            if (j > i) {
                char temp = str[i];
                str[i] = str[j];
                str[j] = temp;
            }
        }
    }
    printf("Reversed string: %s\n", str);

    return 0;
}