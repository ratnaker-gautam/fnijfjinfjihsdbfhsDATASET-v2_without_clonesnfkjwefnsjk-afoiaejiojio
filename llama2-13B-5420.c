//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: dynamic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_STR_LEN 1024

void dynamic_string_example(void);

int main(void)
{
    dynamic_string_example();
    return 0;
}

void dynamic_string_example(void)
{
    // Dynamic string manipulation examples

    // 1. Creating a dynamic string
    char *str = malloc(MAX_STR_LEN * sizeof(char));
    printf("Enter a string: ");
    fgets(str, MAX_STR_LEN, stdin);
    printf("Your dynamic string: %s\n", str);

    // 2. Appending to a dynamic string
    char *str2 = malloc(MAX_STR_LEN * sizeof(char));
    strcat(str2, str);
    printf("Appended string: %s\n", str2);

    // 3. Concatenating two dynamic strings
    char *str3 = malloc(MAX_STR_LEN * sizeof(char));
    strcat(str3, "Hello, ");
    strcat(str3, str);
    printf("Concatenated string: %s\n", str3);

    // 4. Replacing a substring in a dynamic string
    char *str4 = malloc(MAX_STR_LEN * sizeof(char));
    strcpy(str4, "Hello, my ");
    strreplace(str4, "my", "your");
    printf("Replaced string: %s\n", str4);

    // 5. Finding the length of a dynamic string
    char *str5 = malloc(MAX_STR_LEN * sizeof(char));
    strcpy(str5, "Hello, world!");
    printf("Length of string: %d\n", strlen(str5));

    // 6. Freeing a dynamic string
    free(str);
    free(str2);
    free(str3);
    free(str4);
    free(str5);
}

void strreplace(char *str, const char *old_str, const char *new_str)
{
    char *ptr = str;
    while (*ptr != '\0') {
        if (strcmp(ptr, old_str) == 0) {
            *ptr = *new_str;
        }
        ptr++;
    }
}