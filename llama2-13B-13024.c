//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: complete
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_STR_LEN 50

void reverse_str(char *str);
void reverse_word(char *str);
void print_str(char *str);

int main() {
    char str[MAX_STR_LEN];
    printf("Enter a string: ");
    fgets(str, MAX_STR_LEN, stdin);
    print_str(str);

    reverse_word(str);
    print_str(str);

    reverse_str(str);
    print_str(str);

    return 0;
}

void reverse_str(char *str) {
    int i, j;
    char temp;

    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

void reverse_word(char *str) {
    int i, j;
    char temp;

    for (i = 0, j = 0; i < strlen(str); i++) {
        if (isalpha(str[i])) {
            temp = str[i];
            str[j] = temp;
            j++;
        }
    }
    str[j] = '\0';
}

void print_str(char *str) {
    int i;

    for (i = 0; str[i] != '\0'; i++) {
        printf("%c", str[i]);
    }
    printf("\n");
}