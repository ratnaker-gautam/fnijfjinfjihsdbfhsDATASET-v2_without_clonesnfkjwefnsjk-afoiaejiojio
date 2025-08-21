//MISTRAL-7B DATASET v1.0 Category: String manipulation ; Style: detailed
#include <stdio.h>
#include <string.h>

#define MAX_SIZE 100

void reverseString(char *str, int start, int end) {
    char temp;
    while (start < end) {
        temp = str[start];
        str[start] = str[end];
        str[end] = temp;
        start++;
        end--;
    }
}

void printStringInWords(char *str, int size) {
    int i = 0;
    int space = 1;

    while (str[i] != '\0') {
        if (str[i] == ' ') {
            if (space) {
                printf("\n");
                space = 0;
            }
        } else {
            printf("%c", str[i]);
            if (str[i + 1] == ' ') {
                printf(" ");
                i++;
            }
        }
        i++;
    }

    if (space) {
        printf("\n");
    }
}

int main() {
    char str[MAX_SIZE];
    int size;

    printf("Enter a string: ");
    fgets(str, MAX_SIZE, stdin);
    size = strlen(str);

    printf("Original String: ");
    printStringInWords(str, size);

    reverseString(str, 0, size - 1);

    printf("\nReversed String: ");
    printStringInWords(str, size);

    return 0;
}