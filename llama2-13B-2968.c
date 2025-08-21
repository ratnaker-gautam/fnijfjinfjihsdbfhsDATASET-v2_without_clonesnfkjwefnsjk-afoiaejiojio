//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: authentic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LENGTH 50

void print_string(char *str);
void reverse_string(char *str);
void swap_case(char *str);
void shuffle_string(char *str);

int main() {
    char str[MAX_LENGTH];
    printf("Enter a string: ");
    fgets(str, MAX_LENGTH, stdin);

    print_string(str);
    reverse_string(str);
    swap_case(str);
    shuffle_string(str);

    printf("\nOriginal string: %s\n", str);
    printf("Reversed string: %s\n", str);
    printf("Swapped case string: %s\n", str);
    printf("Shuffled string: %s\n", str);

    return 0;
}

void print_string(char *str) {
    printf("String: %s\n", str);
}

void reverse_string(char *str) {
    int i, j;
    char temp;

    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

void swap_case(char *str) {
    int i;
    for (i = 0; i < strlen(str); i++) {
        if (str[i] >= 'A' && str[i] <= 'Z') {
            str[i] = str[i] + ('a' - 'A');
        }
    }
}

void shuffle_string(char *str) {
    int i, j, k;
    char temp;

    for (i = 0; i < strlen(str); i++) {
        for (j = i + 1; j < strlen(str); j++) {
            k = rand() % (j - i) + i;
            temp = str[i];
            str[i] = str[k];
            str[k] = temp;
        }
    }
}