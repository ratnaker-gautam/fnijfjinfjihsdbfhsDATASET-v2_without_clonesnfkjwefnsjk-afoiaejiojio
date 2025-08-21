//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: accurate
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define STRING_MAX_LENGTH 100

void print_string(const char *str) {
    printf("%s\n", str);
}

void reverse_string(char *str) {
    int i, j, temp;

    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

void sort_string(char *str) {
    int i, j, temp;

    for (i = 0; i < strlen(str) - 1; i++) {
        for (j = i + 1; j < strlen(str); j++) {
            if (str[i] > str[j]) {
                temp = str[i];
                str[i] = str[j];
                str[j] = temp;
            }
        }
    }
}

void shuffle_string(char *str) {
    int i, j, temp;
    srand(time(NULL));

    for (i = 0; i < strlen(str); i++) {
        j = rand() % (i + 1);
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

int main() {
    char str[STRING_MAX_LENGTH];
    printf("Enter a string: ");
    fgets(str, STRING_MAX_LENGTH, stdin);

    print_string(str);

    reverse_string(str);
    print_string(str);

    sort_string(str);
    print_string(str);

    shuffle_string(str);
    print_string(str);

    return 0;
}