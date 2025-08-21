//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAGIC_NUMBER 42

void magic_string_generator(char *str) {
    srand(time(NULL));
    int len = strlen(str);
    for (int i = 0; i < len; i++) {
        char c = 'a' + (rand() % 26);
        str[i] = c;
    }
}

int main() {
    char str[50];
    magic_string_generator(str);
    printf("Generated string: %s\n", str);

    char *ptr = str;
    while (*ptr != '\0') {
        if (*ptr == 'a') {
            *ptr = 'A';
        } else if (*ptr == 'a') {
            *ptr = 'a';
        }
        ptr++;
    }
    printf("Uppercase string: %s\n", str);

    char *ptr2 = str;
    while (*ptr2 != '\0') {
        if (*ptr2 == 'A') {
            *ptr2 = 'a';
        } else if (*ptr2 == 'A') {
            *ptr2 = 'A';
        }
        ptr2++;
    }
    printf("Lowercase string: %s\n", str);

    char *ptr3 = str;
    while (*ptr3 != '\0') {
        if (*ptr3 == 'e') {
            *ptr3 = 'E';
        } else if (*ptr3 == 'E') {
            *ptr3 = 'e';
        }
        ptr3++;
    }
    printf("Titlecase string: %s\n", str);

    return 0;
}