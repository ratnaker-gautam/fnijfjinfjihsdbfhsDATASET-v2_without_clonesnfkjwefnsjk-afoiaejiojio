//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: complex
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_STR_LEN 1024
#define MAGIC_STR "The quick brown fox jumps over the lazy dog"

void generate_random_string(char *str) {
    srand(time(NULL));
    int i, j;
    for (i = 0; i < MAX_STR_LEN; i++) {
        str[i] = 'a' + (rand() % 26);
    }
}

void reverse_string(char *str) {
    int i, j;
    for (i = 0; i < MAX_STR_LEN / 2; i++) {
        char temp = str[i];
        str[i] = str[MAX_STR_LEN - i - 1];
        str[MAX_STR_LEN - i - 1] = temp;
    }
}

void print_string(char *str) {
    printf("%s\n", str);
}

int main() {
    char magic_str[MAX_STR_LEN];
    char random_str[MAX_STR_LEN];

    // Generate a random string
    generate_random_string(random_str);

    // Reverse the random string
    reverse_string(random_str);

    // Check if the random string is the magic string
    if (strcmp(random_str, MAGIC_STR) == 0) {
        printf("You got it right! The random string is the magic string.\n");
    } else {
        printf("Oops, you didn't get it right. The random string is not the magic string.\n");
    }

    // Print the magic string
    print_string(MAGIC_STR);

    return 0;
}