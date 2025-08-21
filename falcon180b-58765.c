//Falcon-180B DATASET v1.0 Category: Text processing ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000
#define MAX_WORD_LENGTH 100

int is_alpha(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

int is_digit(char c) {
    return c >= '0' && c <= '9';
}

void remove_punctuation(char* str) {
    int i = 0, j = 0;
    while (str[i]) {
        if (is_alpha(str[i]) || is_digit(str[i])) {
            str[j++] = tolower(str[i]);
        }
        i++;
    }
    str[j] = '\0';
}

int compare_strings(const char* str1, const char* str2) {
    int len1 = strlen(str1);
    int len2 = strlen(str2);
    int min_len = (len1 < len2)? len1 : len2;

    for (int i = 0; i < min_len; i++) {
        if (str1[i]!= str2[i]) {
            return str1[i] - str2[i];
        }
    }

    return len1 - len2;
}

int main() {
    FILE* input_file = fopen("input.txt", "r");
    if (!input_file) {
        printf("Error opening input file.\n");
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, input_file)!= NULL) {
        char* word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            remove_punctuation(word);
            printf("%s ", word);
            word = strtok(NULL, ",.?!;:");
        }
        printf("\n");
    }

    fclose(input_file);

    return 0;
}