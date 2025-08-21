//MISTRAL-7B DATASET v1.0 Category: String manipulation ; Style: high level of detail
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LENGTH 100

void reverse_string(char *str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        char temp = str[i];
        str[i] = str[len - i - 1];
        str[len - i - 1] = temp;
    }
}

void concat_strings(char *str1, char *str2, char *result) {
    int len1 = strlen(str1);
    int len2 = strlen(str2);
    int len_result = len1 + len2 + 1;

    strcpy(result, str1);
    strcat(result, str2);
}

void find_substring(char *str, char *substr) {
    int str_len = strlen(str);
    int substr_len = strlen(substr);
    int i, j;

    for (i = 0; i < str_len - substr_len + 1; i++) {
        j = 0;
        while (str[i + j] == substr[j] && substr[j] != '\0') {
            j++;
        }
        if (substr[j] == '\0') {
            printf("Found substring \"%s\" at position %d\n", substr, i);
            break;
        }
    }
    if (j == strlen(substr)) {
        printf("Substring not found.\n");
    }
}

void replace_substring(char *str, char *old_substr, char *new_substr) {
    int str_len = strlen(str);
    int old_substr_len = strlen(old_substr);
    int new_substr_len = strlen(new_substr);
    int i, j;
    char temp[MAX_LENGTH];

    for (i = 0; i < str_len; i++) {
        strcpy(temp, str + i);
        j = 0;

        while (str[i + j] != '\0' && j < old_substr_len && str[i + j] == old_substr[j]) {
            j++;
        }

        if (j == old_substr_len) {
            strncpy(str + i, new_substr, new_substr_len + 1);
            i += new_substr_len - old_substr_len;
        } else {
            strcpy(str + i, temp);
            i++;
        }
    }
}

void print_string_in_reverse(char *str) {
    int len = strlen(str);
    for (int i = len; i >= 0; i--) {
        printf("%c", str[i]);
    }
    printf("\n");
}

int main() {
    char str1[MAX_LENGTH] = "Hello World!";
    char str2[MAX_LENGTH] = "Reverse this string.";
    char substr[MAX_LENGTH] = "World";
    char result[MAX_LENGTH];

    printf("Original strings:\n");
    printf("str1: %s\n", str1);
    printf("str2: %s\n", str2);

    // Reverse the second string
    reverse_string(str2);
    printf("str2 reversed: %s\n", str2);

    // Concatenate the first and second strings
    concat_strings(str1, str2, result);
    printf("Concatenated strings: %s\n", result);

    // Find substring "World" in the first string
    find_substring(str1, substr);

    // Replace all occurrences of "World" with "Planet" in the first string
    replace_substring(str1, substr, "Planet");
    printf("Replaced string: %s\n", str1);

    // Print the first string in reverse
    print_string_in_reverse(str1);

    return 0;
}