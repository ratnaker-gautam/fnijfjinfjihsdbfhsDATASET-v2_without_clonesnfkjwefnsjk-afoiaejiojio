//MISTRAL-7B DATASET v1.0 Category: String manipulation ; Style: calm
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_STR_LEN 100
#define SUBSTRING_COUNT ((MAX_STR_LEN * (MAX_STR_LEN + 1)) / 2)

void get_substrings(char *str, char substrings[][MAX_STR_LEN], int *count) {
    int i = 0, j = 0;
    *count = 0;

    while (i < strlen(str)) {
        j = i;
        while (str[j + 1] != '\0' && str[j] != '\0') {
            j++;
        }
        strncpy(substrings[*count], str + i, j - i);
        (*count)++;
        i = j;
        i += (j - i);
    }
}

void swap(char *x, char *y, int size) {
    char temp[size];
    strncpy(temp, x, size);
    strncpy(x, y, size);
    strncpy(y, temp, size);
}

void sort_substrings(char substrings[][MAX_STR_LEN], int count) {
    int i, j;
    for (i = 0; i < count - 1; i++) {
        for (j = 0; j < count - i - 1; j++) {
            if (strcmp(substrings[j], substrings[j + 1]) > 0) {
                swap(substrings[j], substrings[j + 1], MAX_STR_LEN);
            }
        }
    }
}

int main() {
    char str[] = "abracadabra";
    char substrings[SUBSTRING_COUNT][MAX_STR_LEN];
    int count = 0;

    get_substrings(str, substrings, &count);

    printf("Substrings before sorting:\n");
    for (int i = 0; i < count; i++) {
        printf("%s\n", substrings[i]);
    }

    sort_substrings(substrings, count);

    printf("\nSubstrings after sorting:\n");
    for (int i = 0; i < count; i++) {
        printf("%s\n", substrings[i]);
    }

    return 0;
}