//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: satisfied
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_LEN 1024

void print_string(const char *str) {
    printf("[%s]", str);
}

void reverse_string(char *str) {
    int i, j, temp;
    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

void rotate_string(char *str, int n) {
    int i, j, k;
    for (i = 0, j = 0; i < strlen(str); i++) {
        k = (i + n) % strlen(str);
        str[j] = str[k];
        j++;
    }
    str[j] = '\0';
}

void shuffle_string(char *str) {
    int i, j, random;
    for (i = 0; i < strlen(str); i++) {
        random = rand() % strlen(str);
        j = i + random;
        if (j < i) {
            char temp = str[i];
            str[i] = str[j];
            str[j] = temp;
        }
    }
}

int main() {
    char str[] = "The quick brown fox jumps over the lazy dog";
    print_string(str);

    reverse_string(str);
    print_string(str);

    rotate_string(str, 3);
    print_string(str);

    shuffle_string(str);
    print_string(str);

    return 0;
}