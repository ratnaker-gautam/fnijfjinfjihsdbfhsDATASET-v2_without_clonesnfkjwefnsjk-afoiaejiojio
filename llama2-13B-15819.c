//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: optimized
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_STR_LEN 1024

void reverse_str(char *str) {
    int i, j, temp;
    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

void reverse_words(char *str) {
    char *token;
    int i, j, k;

    token = strtok(str, " ");
    i = 0;
    j = 0;
    k = 0;

    while (token != NULL) {
        if (i == 0) {
            strcpy(str + j, token);
            j += strlen(token);
            i = 1;
        } else {
            strcpy(str + j, token);
            j += strlen(token);
            k++;
        }
        token = strtok(NULL, " ");
    }
    str[j] = '\0';

    if (k > 1) {
        reverse_str(str);
    }
}

int main() {
    char str[MAX_STR_LEN];

    printf("Enter a string: ");
    fgets(str, MAX_STR_LEN, stdin);

    reverse_words(str);

    printf("Reversed string: %s\n", str);

    return 0;
}