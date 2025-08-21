//Falcon-180B DATASET v1.0 Category: Educational ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <math.h>
#include <time.h>

int main() {
    int i, j, k, m, n, p;
    char str1[100], str2[100];
    char ch;
    bool flag;

    printf("Enter two strings: ");
    fgets(str1, 100, stdin);
    fgets(str2, 100, stdin);

    n = strlen(str1);
    m = strlen(str2);

    if (n!= m) {
        printf("Strings are not of equal length.\n");
        exit(0);
    }

    flag = true;
    for (i = 0; i < n; i++) {
        if (isalpha(str1[i]) && isalpha(str2[i])) {
            if (tolower(str1[i])!= tolower(str2[i])) {
                flag = false;
                break;
            }
        } else if (isdigit(str1[i]) && isdigit(str2[i])) {
            if (str1[i]!= str2[i]) {
                flag = false;
                break;
            }
        } else if (str1[i]!= str2[i]) {
            flag = false;
            break;
        }
    }

    if (flag) {
        printf("Strings are anagrams.\n");
    } else {
        printf("Strings are not anagrams.\n");
    }

    return 0;
}