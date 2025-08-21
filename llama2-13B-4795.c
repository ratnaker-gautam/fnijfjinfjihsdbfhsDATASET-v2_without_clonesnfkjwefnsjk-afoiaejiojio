//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: optimized
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MIN_STRLEN 3
#define MAX_STRLEN 1024

// Function to generate a random string
void generate_random_string(char *str, int len) {
    srand(time(NULL));
    for (int i = 0; i < len; i++) {
        str[i] = 'a' + (rand() % 26);
    }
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
    int i = 0;
    char *common_prefix = NULL;

    while (i < len1 && i < len2) {
        if (str1[i] == str2[i]) {
            common_prefix = str1 + i;
            i++;
        } else {
            break;
        }
    }

    return common_prefix;
}

int main() {
    char str1[MAX_STRLEN];
    char str2[MAX_STRLEN];
    char *common_prefix;

    // Generate two random strings
    generate_random_string(str1, 10);
    generate_random_string(str2, 10);

    // Find the longest common prefix of the two strings
    common_prefix = find_longest_common_prefix(str1, str2);

    // Reverse the two strings
    reverse_string(str1);
    reverse_string(str2);

    // Print the common prefix and the reversed strings
    printf("Common prefix: %s\n", common_prefix);
    printf("Reversed str1: %s\n", str1);
    printf("Reversed str2: %s\n", str2);

    return 0;
}