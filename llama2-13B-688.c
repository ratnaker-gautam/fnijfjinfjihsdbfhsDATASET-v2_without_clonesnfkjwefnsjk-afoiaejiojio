//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: careful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_STR_LEN 100

// Function to reverse a string
void reverse_str(char *str) {
    int i, j;
    char temp;

    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

// Function to capitalize the first letter of a string
void capitalize_first_letter(char *str) {
    if (str[0] == 'a' || str[0] == 'A') {
        str[0] = str[0] - 'a' + 'A';
    }
}

// Function to remove duplicates from a string
void remove_duplicates(char *str) {
    int i, j;
    char temp;

    for (i = 0, j = 1; i < strlen(str); i++) {
        if (str[i] != str[j - 1]) {
            str[j] = str[i];
            j++;
        }
    }
    str[j] = '\0';
}

// Function to replace all occurrences of a word in a string
void replace_word(char *str, char *word, char *replace) {
    int i, j;
    char temp[20];

    for (i = 0, j = 0; str[i] != '\0'; i++) {
        if (strcmp(str + i, word) == 0) {
            strcpy(temp, str + j);
            j += strlen(replace) - strlen(word);
            strcpy(str + j, replace);
            i += strlen(replace) - strlen(word);
        }
    }
}

int main() {
    char str[] = "Hello World! How are you today?";
    char *p;

    // Reverse the string
    reverse_str(str);
    printf("Reversed string: %s\n", str);

    // Capitalize the first letter
    capitalize_first_letter(str);
    printf("Capitalized string: %s\n", str);

    // Remove duplicates
    remove_duplicates(str);
    printf("String after removing duplicates: %s\n", str);

    // Replace all occurrences of "World" with "Universe"
    replace_word(str, "World", "Universe");
    printf("String after replacing World: %s\n", str);

    return 0;
}