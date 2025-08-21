//MISTRAL-7B DATASET v1.0 Category: Searching algorithm ; Style: peaceful
#include <stdio.h>
#include <string.h>

#define SIZE 100

void print_array(char arr[]) {
    int i;
    printf("[");
    for (i = 0; arr[i] != '\0'; i++) {
        printf("%c, ", arr[i]);
    }
    printf("\b\b]");
}

int c_searching(char haystack[], char needle[]) {
    int i, j, flag = 0;
    int needle_length = strlen(needle);

    for (i = 0; haystack[i] != '\0'; i++) {
        j = 0;
        while (haystack[i + j] == needle[j] && needle[j] != '\0') {
            j++;
            if (needle_length == j) {
                flag = 1;
                break;
            }
        }
        if (flag)
            break;
    }

    return flag;
}

int main() {
    char haystack[SIZE] = "The quick brown fox jumps over the lazy dog";
    char needle[SIZE] = "lazy";

    if (c_searching(haystack, needle)) {
        printf("Found needle in haystack!\n");
        print_array(haystack);
        print_array(needle);
    } else {
        printf("Needle not found in haystack.\n");
        print_array(haystack);
        print_array(needle);
    }

    return 0;
}