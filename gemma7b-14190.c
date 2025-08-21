//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: inquisitive
#include <stdio.h>
#include <string.h>

int main() {
    char str[100] = "This is a C syntax parsing example.";
    char *p = str;
    int state = 0;
    int i = 0;

    while (*p) {
        switch (state) {
            case 0:
                if (*p >= 'a' && *p <= 'z') {
                    state = 1;
                    i = 0;
                } else if (*p == ' ') {
                    state = 2;
                } else {
                    printf("Error: Unexpected character.\n");
                    return 1;
                }
                break;
            case 1:
                if (*p >= 'a' && *p <= 'z') {
                    i++;
                } else if (*p == ' ') {
                    state = 2;
                    printf("Word: %s\n", str + i - 1);
                    i = 0;
                } else {
                    printf("Error: Unexpected character.\n");
                    return 1;
                }
                break;
            case 2:
                if (*p >= 'a' && *p <= 'z') {
                    state = 1;
                    i = 0;
                } else if (*p == ' ') {
                    state = 0;
                } else {
                    printf("Error: Unexpected character.\n");
                    return 1;
                }
                break;
        }
        p++;
    }

    return 0;
}