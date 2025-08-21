//MISTRAL-7B DATASET v1.0 Category: String manipulation ; Style: recursive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LEN 1000

void reverse(char *str, int start, int end);
int find_substr(char *s, char *substr, int index, int *substr_start, int *substr_len);

int main() {
    char s[MAX_LEN], substr[MAX_LEN];
    int substr_start, substr_len;

    printf("Enter a string: ");
    fgets(s, sizeof(s), stdin);
    s[strcspn(s, "\n")] = '\0';

    printf("Enter a substring: ");
    fgets(substr, sizeof(substr), stdin);
    substr[strcspn(substr, "\n")] = '\0';

    if (find_substr(s, substr, 0, &substr_start, &substr_len) == 1) {
        reverse(s, substr_start, substr_start + substr_len - 1);
        printf("String after reversing substring '%s': %s\n", substr, s);
    } else {
        printf("Substring not found!\n");
    }

    return 0;
}

void reverse(char *str, int start, int end) {
    char temp;

    if (start >= end)
        return;

    temp = str[start];
    str[start] = str[end];
    str[end] = temp;

    reverse(str, start + 1, end - 1);
}

int find_substr(char *s, char *substr, int index, int *substr_start, int *substr_len) {
    int i, sub_index, match = 0;

    if (index >= strlen(s)) {
        if (match == 0)
            return 0;
        return 1;
    }

    if (s[index] != substr[0]) {
        return find_substr(s, substr, index + 1, substr_start, substr_len);
    }

    sub_index = 0;
    match = 1;

    while (substr[sub_index] != '\0' && s[index + sub_index] != '\0' && substr[sub_index] == s[index + sub_index]) {
        sub_index++;
    }

    if (substr[sub_index] == '\0') {
        *substr_start = index;
        *substr_len = sub_index + 1;
        return 1;
    }

    return find_substr(s, substr, index + 1, substr_start, substr_len);
}