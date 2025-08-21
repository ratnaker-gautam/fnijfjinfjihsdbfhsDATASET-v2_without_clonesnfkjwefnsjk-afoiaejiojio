//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: curious
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LENGTH 1024

// Define a function to reverse a string
void reverse_string(char *str) {
    int i, j;
    char temp;

    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

// Define a function to capitalize the first letter of each word
void capitalize_words(char *str) {
    char *p, *q;

    for (p = str; *p != '\0'; p++) {
        if (*p == ' ' || *p == '\n') {
            q = p + 1;
            while (*q == ' ') {
                q++;
            }
            *p = toupper(*p);
            while (q < p) {
                *q = *p;
                q++;
                p++;
            }
        }
    }
}

// Define a function to replace all occurrences of a word
void replace_word(char *str, char *old_word, char *new_word) {
    char *p, *q;

    for (p = str; *p != '\0'; p++) {
        if (*p == ' ' || *p == '\n') {
            q = p + 1;
            while (*q == ' ') {
                q++;
            }
            if (strncmp(q, old_word, strcspn(q, old_word)) == 0) {
                strcpy(q, new_word);
            }
        }
    }
}

int main() {
    char str[] = "Hello, my name is Sherlock Holmes. I am a curious detective.";
    char new_str[MAX_LENGTH];

    // Reverse the string
    reverse_string(str);
    printf("Reversed string: %s\n", str);

    // Capitalize the first letter of each word
    capitalize_words(str);
    printf("Capitalized string: %s\n", str);

    // Replace all occurrences of "detective" with "super sleuth"
    replace_word(str, "detective", "super sleuth");
    printf("Replaced string: %s\n", str);

    // Generate a random word to replace "super sleuth" with
    char random_word[] = "genius";
    replace_word(str, "super sleuth", random_word);
    printf("Final replaced string: %s\n", str);

    return 0;
}