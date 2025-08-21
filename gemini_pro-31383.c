//GEMINI-pro DATASET v1.0 Category: String manipulation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Custom string manipulation functions
char *str_replace(char *str, char *old, char *new) {
    char *pos, *ret;
    int len = strlen(old);
    if (len <= 0) return str;
    if ((ret = malloc(strlen(str) + strlen(new) - len + 1)) == NULL) return NULL;
    while ((pos = strstr(str, old)) != NULL) {
        strncpy(ret, str, pos - str);
        strcpy(ret + (pos - str), new);
        strcpy(ret + (pos - str) + strlen(new), pos + len);
        str = ret + (pos - str) + strlen(new);
    }
    strcpy(ret, str);
    return ret;
}

char *str_repeat(char *str, int num) {
    char *ret;
    int len = strlen(str) * num;
    if ((ret = malloc(len + 1)) == NULL) return NULL;
    for (int i = 0; i < num; i++) {
        strcpy(ret + i * strlen(str), str);
    }
    ret[len] = '\0';
    return ret;
}

char *str_join(char **strs, int num) {
    int len = 0;
    for (int i = 0; i < num; i++) {
        len += strlen(strs[i]);
    }
    len += num - 1;
    char *ret = malloc(len + 1);
    int pos = 0;
    for (int i = 0; i < num; i++) {
        strcpy(ret + pos, strs[i]);
        pos += strlen(strs[i]);
        if (i < num - 1) {
            ret[pos++] = ',';
        }
    }
    ret[len] = '\0';
    return ret;
}

// Main program
int main() {
    // String manipulation examples
    char str[] = "Hello, world!";
    char *new_str = str_replace(str, "Hello", "Bonjour");
    printf("Replaced: %s\n", new_str);
    free(new_str);

    new_str = str_repeat("**", 10);
    printf("Repeated: %s\n", new_str);
    free(new_str);

    char *strs[] = {"foo", "bar", "baz"};
    new_str = str_join(strs, 3);
    printf("Joined: %s\n", new_str);
    free(new_str);

    // String formatting examples
    int num = 12345;
    double pi = 3.14159265;
    char *formatted_str;

    // snprintf() can be used to format strings into a buffer
    int len = snprintf(NULL, 0, "Number: %d, Pi: %.2f", num, pi);
    formatted_str = malloc(len + 1);
    snprintf(formatted_str, len + 1, "Number: %d, Pi: %.2f", num, pi);
    printf("Formatted: %s\n", formatted_str);
    free(formatted_str);

    // asprintf() allocates and formats a string
    asprintf(&formatted_str, "Number: %d, Pi: %.2f", num, pi);
    printf("Formatted: %s\n", formatted_str);
    free(formatted_str);

    return 0;
}