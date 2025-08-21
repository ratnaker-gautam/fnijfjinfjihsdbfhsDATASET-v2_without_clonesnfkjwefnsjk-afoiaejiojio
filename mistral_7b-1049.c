//MISTRAL-7B DATASET v1.0 Category: String manipulation ; Style: romantic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LENGTH 50

void strcpy_romantic(char *dest, char *src) {
    int i;
    for (i = 0; i < strlen(src) && i < MAX_LENGTH; i++) {
        dest[i] = src[i];
    }
    dest[i] = '\0';
}

void strcat_romantic(char *dest, char *src) {
    int dest_len = strlen(dest), src_len = strlen(src), i;
    for (i = 0; i < src_len && (dest_len + i) < MAX_LENGTH; i++) {
        dest[dest_len + i] = src[i];
    }
    dest[dest_len + i] = '\0';
}

void strtransform_romantic(char *str) {
    int i;
    for (i = 0; str[i] != '\0'; i++) {
        if (str[i] == 'I' && (i > 0 && (str[i-1] == ' ' || str[i-1] == '\0'))) {
            str[i] = 'O';
        }
        else if (str[i] == 'Y' && (i > 0 && (str[i-1] == ' ' || str[i-1] == '\0'))) {
            str[i] = 'U';
        }
        else if (str[i] == ' ' && (i > 0 && str[i-1] == 'O')) {
            str[i-1] = 'O';
            str[i] = 'R';
        }
    }
}

int main() {
    char str1[MAX_LENGTH] = "I LOVE YOU";
    char str2[MAX_LENGTH] = "YOU ARE MINE";
    char result[MAX_LENGTH];

    strcpy_romantic(result, str1);
    strcat_romantic(result, " OUR ");
    strcat_romantic(result, str2);
    strcat_romantic(result, " IS ");
    strcat_romantic(result, " MINE");

    strtransform_romantic(result);

    printf("%s\n", result);

    return 0;
}