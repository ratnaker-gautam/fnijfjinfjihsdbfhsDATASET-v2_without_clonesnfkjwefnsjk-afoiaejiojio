//GEMINI-pro DATASET v1.0 Category: Palindrome Checker ; Style: multivariable
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

bool check_palindrome(const char *str1, const char *str2) {
    if (str1 == NULL || str2 == NULL) {
        return false;
    }

    int len1 = 0;
    while (str1[len1] != '\0') {
        len1++;
    }

    int len2 = 0;
    while (str2[len2] != '\0') {
        len2++;
    }

    if (len1 != len2) {
        return false;
    }

    for (int i = 0; i < len1; i++) {
        if (str1[i] != str2[len1 - 1 - i]) {
            return false;
        }
    }

    return true;
}

int main() {
    char str1[] = "kayak";
    char str2[] = "racecar";
    char str3[] = "hello";

    if (check_palindrome(str1, str1)) {
        printf("%s is a palindrome\n", str1);
    } else {
        printf("%s is not a palindrome\n", str1);
    }

    if (check_palindrome(str2, str2)) {
        printf("%s is a palindrome\n", str2);
    } else {
        printf("%s is not a palindrome\n", str2);
    }

    if (check_palindrome(str3, str3)) {
        printf("%s is a palindrome\n", str3);
    } else {
        printf("%s is not a palindrome\n", str3);
    }

    return 0;
}