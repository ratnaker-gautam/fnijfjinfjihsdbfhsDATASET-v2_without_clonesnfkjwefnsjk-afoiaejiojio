//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: active
#include <stdio.h>
#include <string.h>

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

// Function to find the first occurrence of a substring
char *find_first(char *haystack, char *needle) {
    int i, j;

    for (i = 0, j = strlen(haystack) - strlen(needle) + 1; i < j; i++) {
        if (strstr(haystack + i, needle) != NULL) {
            return haystack + i;
        }
    }

    return NULL;
}

// Function to replace all occurrences of a substring
void replace_all(char *string, char *old_sub, char *new_sub) {
    int i, j;

    for (i = 0, j = 0; i < strlen(string); i++) {
        if (string[i] == old_sub[0]) {
            j++;
            string[j] = new_sub[0];
        } else if (j > 0) {
            string[j] = old_sub[0];
            j--;
        }
    }
}

int main() {
    char str[] = "The quick brown fox jumps over the lazy dog";
    char *sub = "lazy";
    char *new_sub = "hardworking";

    // Reverse the string
    reverse_string(str);

    // Find the first occurrence of the substring
    char *pos = find_first(str, sub);

    // Replace all occurrences of the substring
    replace_all(str, sub, new_sub);

    printf("%s\n", str);

    return 0;
}