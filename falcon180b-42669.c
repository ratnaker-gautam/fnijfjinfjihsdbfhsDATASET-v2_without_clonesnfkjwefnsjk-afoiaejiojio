//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 1000
#define TRUE 1
#define FALSE 0

typedef struct {
    char data[MAX_SIZE];
    int size;
} String;

void init_string(String* str) {
    str->size = 0;
    str->data[0] = '\0';
}

void append_char(String* str, char c) {
    if (str->size >= MAX_SIZE - 1) {
        printf("Error: String too long!\n");
        exit(1);
    }
    str->data[str->size++] = c;
    str->data[str->size] = '\0';
}

void print_string(String str) {
    printf("%s", str.data);
}

void paranoid_reverse_string(String* str) {
    int i = 0, j = str->size - 1;
    while (i < j) {
        char temp = str->data[i];
        str->data[i++] = str->data[j];
        str->data[j--] = temp;
    }
}

int main() {
    String input_string;
    init_string(&input_string);

    printf("Enter a string: ");
    char c;
    while ((c = getchar())!= '\n') {
        append_char(&input_string, c);
    }

    printf("Original string: ");
    print_string(input_string);

    paranoid_reverse_string(&input_string);

    printf("Reversed string: ");
    print_string(input_string);

    return 0;
}