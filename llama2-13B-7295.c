//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: dynamic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_STR_LEN 100

void manipulate_strings(char *str1, char *str2, char *str3) {
    int i, j, k;
    char temp[MAX_STR_LEN];

    // Reverse the order of the strings
    for (i = 0; i < strlen(str1); i++) {
        temp[i] = str1[strlen(str1) - i - 1];
    }
    str1[0] = '\0';
    for (j = 0; j < strlen(str2); j++) {
        temp[j] = str2[j];
    }
    str2[0] = '\0';
    for (k = 0; k < strlen(str3); k++) {
        temp[k] = str3[k];
    }
    str3[0] = '\0';

    // Concatenate the strings
    for (i = 0; i < strlen(str1); i++) {
        str1[i] = temp[i];
    }
    for (j = 0; j < strlen(str2); j++) {
        str2[j] = temp[j];
    }
    for (k = 0; k < strlen(str3); k++) {
        str3[k] = temp[k];
    }

    // Swap the strings
    char *tmp = str1;
    str1 = str2;
    str2 = str3;
    str3 = tmp;

    // Print the modified strings
    printf("Modified strings:\n");
    printf("str1: %s\n", str1);
    printf("str2: %s\n", str2);
    printf("str3: %s\n", str3);
}

int main() {
    char str1[] = "Hello";
    char str2[] = "World";
    char str3[] = "!";

    manipulate_strings(str1, str2, str3);

    return 0;
}