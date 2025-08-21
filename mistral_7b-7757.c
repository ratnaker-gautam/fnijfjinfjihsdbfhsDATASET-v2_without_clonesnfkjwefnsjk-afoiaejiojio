//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: puzzling
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LEN 256

void reverse_string(char *str) {
    int start = 0, end = strlen(str) - 1;
    while (start < end) {
        char temp = str[start];
        str[start] = str[end];
        str[end] = temp;
        start++;
        end--;
    }
}

int main() {
    char input[MAX_LEN];
    char reversed[MAX_LEN];
    int i, len, word_len;
    char *token;

    printf("Enter text: ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = '\0';

    len = strlen(input);

    for (i = 0; i < len; i++) {
        if (isalpha(input[i])) {
            input[i] = toupper(input[i]);
        }
    }

    strcpy(reversed, input);
    reverse_string(reversed);

    printf("Original text: %s\n", input);
    printf("Reversed text: ");

    token = strtok(reversed, " ");
    while (token != NULL) {
        for (i = 0, word_len = strlen(token); i < word_len / 2; i++) {
            char temp = token[i];
            token[i] = token[word_len - i - 1];
            token[word_len - i - 1] = temp;
        }
        printf("%s ", token);
        token = strtok(NULL, " ");
    }

    printf("\n");
    return 0;
}