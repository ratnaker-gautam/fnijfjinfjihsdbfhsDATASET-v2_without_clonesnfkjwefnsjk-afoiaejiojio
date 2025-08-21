//MISTRAL-7B DATASET v1.0 Category: Text to ASCII art generator ; Style: modular
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 20

void print_star(int size) {
    int i;
    for(i = 0; i < size; i++)
        putchar('*');
    putchar('\n');
}

void print_triangle(int size) {
    int i, j;
    for(i = 0; i < size; i++) {
        for(j = size - i; j > 0; j--)
            putchar(' ');
        for(j = 0; j <= i; j++)
            putchar('*');
        putchar('\n');
    }
}

void print_square(int size) {
    int i, j;
    for(i = 0; i < size; i++) {
        for(j = 0; j < size; j++)
            putchar('*');
        putchar('\n');
    }
}

void print_smile(int size) {
    int i;
    print_triangle(size / 2);
    for(i = 0; i < size; i++)
        putchar('*');
    putchar('\n');
    print_triangle(size / 2);
    putchar('O');
    putchar('\n');
    print_triangle(size / 2 - 1);
}

void text_to_ascii(char text[MAX_LENGTH]) {
    int length = strlen(text);
    if(length > MAX_LENGTH) {
        printf("Error: Text length exceeds maximum allowed length.\n");
        return;
    }

    char first_char = text[0];
    first_char = toupper(first_char);

    switch(first_char) {
        case 'S':
            print_smile(length * 2);
            break;
        case 'T':
            print_star(length * 2);
            break;
        case 'Q':
            print_square(length * 2);
            break;
        case 'P':
            print_triangle(length);
            break;
        default:
            printf("Error: Unsupported character.\n");
            return;
    }
}

int main(void) {
    char text[MAX_LENGTH];

    printf("Enter text: ");
    fgets(text, sizeof(text), stdin);
    text_to_ascii(text);

    return 0;
}