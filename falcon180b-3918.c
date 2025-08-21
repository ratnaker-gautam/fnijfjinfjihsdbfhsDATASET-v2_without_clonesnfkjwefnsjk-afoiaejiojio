//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STRING_LENGTH 100

typedef struct {
    char *string;
    int length;
} string_t;

void init_string(string_t *s) {
    s->string = (char *)malloc(MAX_STRING_LENGTH * sizeof(char));
    if (s->string == NULL) {
        printf("Error: Could not allocate memory for string.\n");
        exit(1);
    }
    s->length = 0;
}

void clear_string(string_t *s) {
    if (s->string!= NULL) {
        free(s->string);
        s->string = NULL;
        s->length = 0;
    }
}

void append_char(string_t *s, char c) {
    if (s->length >= MAX_STRING_LENGTH) {
        printf("Error: String length exceeded maximum limit.\n");
        exit(1);
    }
    s->string[s->length++] = c;
    s->string[s->length] = '\0';
}

void remove_last_char(string_t *s) {
    if (s->length <= 0) {
        printf("Error: String is empty.\n");
        exit(1);
    }
    s->string[--s->length] = '\0';
}

void reverse_string(string_t *s) {
    char *start = s->string;
    char *end = start + s->length - 1;
    while (start < end) {
        char temp = *start;
        *start++ = *end;
        *end-- = temp;
    }
}

int is_palindrome(string_t *s) {
    if (s->length <= 1) {
        return 1;
    }
    reverse_string(s);
    int i;
    for (i = 0; i < s->length / 2; i++) {
        if (tolower(s->string[i])!= tolower(s->string[s->length - i - 1])) {
            return 0;
        }
    }
    return 1;
}

int main() {
    string_t input_string;
    init_string(&input_string);

    printf("Enter a string: ");
    char c;
    while ((c = getchar())!= '\n') {
        append_char(&input_string, c);
    }

    if (is_palindrome(&input_string)) {
        printf("The string is a palindrome.\n");
    } else {
        printf("The string is not a palindrome.\n");
    }

    clear_string(&input_string);
    return 0;
}