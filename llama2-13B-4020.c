//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: optimized
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define STRING_LEN 1024
#define LENGTH_DIGITS 5

// Function to generate a random string of given length
void generate_random_string(char *str, int len) {
    srand(time(NULL));
    for (int i = 0; i < len; i++) {
        str[i] = 'a' + (rand() % 26);
    }
    str[len] = '\0';
}

// Function to reverse a string
void reverse_string(char *str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        char temp = str[i];
        str[i] = str[len - i - 1];
        str[len - i - 1] = temp;
    }
}

// Function to find the longest common prefix of two strings
char *find_longest_common_prefix(char *str1, char *str2) {
    int len1 = strlen(str1);
    int len2 = strlen(str2);
    int max_len = len1 > len2 ? len1 : len2;
    char *prefix = malloc(max_len + 1);
    int i = 0;
    for (; i < max_len; i++) {
        if (str1[i] == str2[i]) {
            prefix[i] = str1[i];
        } else {
            break;
        }
    }
    prefix[i] = '\0';
    return prefix;
}

int main() {
    char str1[STRING_LEN];
    char str2[STRING_LEN];
    generate_random_string(str1, STRING_LEN);
    generate_random_string(str2, STRING_LEN);
    char *longest_common_prefix = find_longest_common_prefix(str1, str2);
    printf("Longest common prefix: %s\n", longest_common_prefix);
    free(longest_common_prefix);
    reverse_string(str1);
    reverse_string(str2);
    printf("Reversed strings: %s %s\n", str1, str2);
    return 0;
}