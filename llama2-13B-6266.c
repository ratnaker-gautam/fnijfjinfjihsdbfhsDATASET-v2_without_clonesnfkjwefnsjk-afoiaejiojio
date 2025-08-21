//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: detailed
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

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

// Function to capitalize each word in a sentence
void capitalize_words(char *str) {
    char *word;

    word = strtok(str, " ");
    while (word != NULL) {
        char *p = word;
        while (*p != ' ' && *p != '\0') {
            *p = toupper(*p);
            p++;
        }
        word = strtok(NULL, " ");
    }
}

// Function to replace all occurrences of a substring in a string
void replace_substr(char *str, char *old_substr, char *new_substr) {
    char *ptr = strstr(str, old_substr);

    while (ptr != NULL) {
        ptr[0] = new_substr[0];
        ptr[1] = new_substr[1];
        ptr += 2;
        while (*ptr != '\0') {
            ptr++;
        }
        ptr--;
    }
}

int main() {
    char str[] = "I love to eat pizza and drink beer.";

    // Reverse the string
    reverse_string(str);
    printf("Reversed string: %s\n", str);

    // Capitalize each word in the string
    capitalize_words(str);
    printf("Capitalized string: %s\n", str);

    // Replace all occurrences of "pizza" with "taco"
    replace_substr(str, "pizza", "taco");
    printf("Modified string: %s\n", str);

    return 0;
}