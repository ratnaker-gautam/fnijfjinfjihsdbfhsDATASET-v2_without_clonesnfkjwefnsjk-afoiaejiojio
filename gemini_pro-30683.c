//GEMINI-pro DATASET v1.0 Category: String manipulation ; Style: systematic
#include <stdio.h>
#include <string.h>

int main() {
    char str1[] = "Hello, world!";
    char str2[20];

    // Copy str1 to str2
    strcpy(str2, str1);
    printf("str2: %s\n", str2);

    // Concatenate "!" to str2
    strcat(str2, "!");
    printf("str2: %s\n", str2);

    // Compare str1 and str2
    int result = strcmp(str1, str2);
    if (result == 0) {
        printf("str1 and str2 are equal.\n");
    } else if (result < 0) {
        printf("str1 is less than str2.\n");
    } else {
        printf("str1 is greater than str2.\n");
    }

    // Find the length of str1
    int length = strlen(str1);
    printf("Length of str1: %d\n", length);

    // Find the first occurrence of 'o' in str1
    char *p = strchr(str1, 'o');
    if (p != NULL) {
        printf("First occurrence of 'o' in str1: %s\n", p);
    }

    // Find the last occurrence of 'o' in str1
    p = strrchr(str1, 'o');
    if (p != NULL) {
        printf("Last occurrence of 'o' in str1: %s\n", p);
    }

    // Reverse str1
    int i, j;
    for (i = 0, j = strlen(str1) - 1; i < j; i++, j--) {
        char temp = str1[i];
        str1[i] = str1[j];
        str1[j] = temp;
    }
    printf("Reversed str1: %s\n", str1);

    // Convert str1 to uppercase
    for (i = 0; str1[i] != '\0'; i++) {
        str1[i] = toupper(str1[i]);
    }
    printf("str1 in uppercase: %s\n", str1);

    // Convert str1 to lowercase
    for (i = 0; str1[i] != '\0'; i++) {
        str1[i] = tolower(str1[i]);
    }
    printf("str1 in lowercase: %s\n", str1);

    // Tokenize str1 on the space character
    char *tokens[10];
    int num_tokens = 0;
    char *token = strtok(str1, " ");
    while (token != NULL) {
        tokens[num_tokens++] = token;
        token = strtok(NULL, " ");
    }
    printf("Tokens:\n");
    for (i = 0; i < num_tokens; i++) {
        printf("%s\n", tokens[i]);
    }

    return 0;
}