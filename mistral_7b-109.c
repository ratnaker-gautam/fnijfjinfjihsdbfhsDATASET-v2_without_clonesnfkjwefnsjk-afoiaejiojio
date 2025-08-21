//MISTRAL-7B DATASET v1.0 Category: User Input Sanitizer ; Style: innovative
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_INPUT 100
#define MAX_TOKEN 50

typedef struct {
    char token[MAX_TOKEN];
    int length;
} token_t;

token_t input[MAX_INPUT];
int count = 0;

void sanitize(char *str) {
    int i, j;
    for (i = 0; str[i] != '\0'; i++) {
        if (str[i] >= 'A' && str[i] <= 'Z') {
            str[i] += 32;
        } else if (str[i] >= 'a' && str[i] <= 'z') {
            continue;
        } else if (str[i] == ' ' || str[i] == '\t') {
            continue;
        } else {
            for (j = i; str[j] != '\0'; j++) {
                str[j] = str[j + 1];
            }
            str[j] = '\0';
            i--;
        }
    }
}

int main() {
    char input_str[MAX_INPUT];
    char *token;
    int i;

    printf("Enter some input: ");
    fgets(input_str, sizeof(input_str), stdin);
    sanitize(input_str);

    token = strtok(input_str, " ");
    while (token != NULL) {
        strcpy(input[count].token, token);
        input[count].length = strlen(token);
        count++;
        token = strtok(NULL, " ");
    }

    printf("Your input has been sanitized and tokenized:\n");
    for (i = 0; i < count; i++) {
        printf("Token %d: %s, Length: %d\n", i + 1, input[i].token, input[i].length);
    }

    return 0;
}