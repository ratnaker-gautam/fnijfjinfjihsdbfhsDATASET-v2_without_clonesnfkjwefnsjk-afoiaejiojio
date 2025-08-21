//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: curious
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LENGTH 1024

// Function to generate a random string
void generate_random_string(char *str) {
    srand(time(NULL));
    int i;
    for (i = 0; i < MAX_LENGTH; i++) {
        str[i] = 'a' + (rand() % 26);
    }
    str[i] = '\0';
}

// Function to reverse a string
void reverse_string(char *str) {
    int i, j;
    char temp;
    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

// Function to find the longest common prefix of two strings
void find_longest_common_prefix(char *str1, char *str2) {
    int i, j;
    char temp;
    for (i = 0, j = 0; i < strlen(str1) && j < strlen(str2);) {
        if (str1[i] == str2[j]) {
            i++;
            j++;
        } else {
            break;
        }
    }
    strcpy(str1 + i - j, str2 + j);
}

int main() {
    char str1[MAX_LENGTH];
    char str2[MAX_LENGTH];
    char result[MAX_LENGTH];

    // Generate two random strings
    generate_random_string(str1);
    generate_random_string(str2);

    // Find the longest common prefix of the two strings
    find_longest_common_prefix(str1, str2);

    // Reverse the result string
    reverse_string(result);

    // Print the result
    printf("%s\n", result);

    return 0;
}