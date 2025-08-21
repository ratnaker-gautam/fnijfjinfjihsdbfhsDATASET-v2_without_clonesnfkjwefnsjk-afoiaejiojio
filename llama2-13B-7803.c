//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: satisfied
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_STR_LEN 1024

int main() {
    char *str = "Hello, world!";
    char *new_str = "I'm a new string!";
    char *result = "";

    // 1. Capitalize the first letter of the string
    str[0] = toupper(str[0]);

    // 2. Add a space at the end of the string
    str[strlen(str)] = ' ';

    // 3. Append a new string to the end of the original string
    strcat(str, new_str);

    // 4. Replace all occurrences of "world" with "galaxy"
    replace(str, "world", "galaxy");

    // 5. Remove all whitespace characters from the string
    trim(str);

    // 6. Print the modified string
    printf("%s\n", str);

    return 0;
}

// Functions

void replace(char *str, const char *old, const char *new) {
    int i = 0;
    while ((i = strcspn(str, old)) != 0) {
        str[i] = new[0];
    }
}

void trim(char *str) {
    int i = 0;
    while (isspace(str[i])) {
        i++;
    }
    while (isspace(str[strlen(str) - i - 1])) {
        str[strlen(str) - i - 1] = '\0';
    }
}