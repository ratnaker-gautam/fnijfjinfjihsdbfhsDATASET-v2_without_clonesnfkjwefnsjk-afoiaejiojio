//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: optimized
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_STR_LEN 1024

void optimize_str(char *str) {
    char *ptr = str;
    char *end = ptr + strlen(ptr);
    char *start = ptr;

    // Remove leading and trailing whitespaces
    while (isspace(*ptr)) {
        ptr++;
    }
    end--;
    while (end > start && isspace(end[0])) {
        end--;
    }
    start = ptr;
    end = end + 1;

    // Remove consecutive whitespaces
    while (start < end) {
        if (!isspace(start[0]) && !isspace(end[0])) {
            break;
        }
        start++;
        end++;
    }

    // Trim quotes
    if (strcmp(start, "\"") == 0) {
        start++;
        end -= 2;
    } else if (strcmp(end, "\"") == 0) {
        start -= 2;
        end++;
    }

    // Lowercase the string
    for (ptr = start; ptr < end; ptr++) {
        *ptr = tolower(*ptr);
    }

    // Remove duplicates
    while (start < end) {
        if (strchr(start, *ptr) == NULL) {
            *ptr = '\0';
            break;
        }
        start++;
    }

    // Print the optimized string
    printf("Optimized string: %s\n", start);
}

int main() {
    char str[MAX_STR_LEN] = "   Hello   World   ";
    optimize_str(str);
    return 0;
}