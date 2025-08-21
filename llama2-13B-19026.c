//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: complete
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_STR_LEN 100
#define CHAR_COUNT 5

void print_random_string(char *str);
void reverse_string(char *str);
void repeat_string(char *str, int count);
void shuffle_string(char *str);

int main() {
    char str[MAX_STR_LEN];
    srand(time(NULL));

    // Generate a random string
    print_random_string(str);

    // Reverse the string
    reverse_string(str);

    // Repeat the string multiple times
    repeat_string(str, CHAR_COUNT);

    // Shuffle the string
    shuffle_string(str);

    printf("Original string: %s\n", str);
    printf("Reversed string: %s\n", str);
    printf("Repeated string: %s\n", str);
    printf("Shuffled string: %s\n", str);

    return 0;
}

void print_random_string(char *str) {
    int i;
    for (i = 0; i < MAX_STR_LEN; i++) {
        str[i] = 'a' + (rand() % 26);
    }
}

void reverse_string(char *str) {
    int i, j;
    for (i = 0, j = MAX_STR_LEN - 1; i < j; i++, j--) {
        char temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

void repeat_string(char *str, int count) {
    int i;
    for (i = 0; i < count; i++) {
        strcat(str, str);
    }
}

void shuffle_string(char *str) {
    int i, j;
    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        char temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}