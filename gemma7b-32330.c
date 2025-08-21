//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: mind-bending
#include <stdio.h>
#include <string.h>

void parser(char **str) {
    char *p = str[0];
    char ch;
    int state = 0;
    while ((ch = *p++) != '\0') {
        switch (state) {
            case 0:
                if (ch >= 'a' && ch <= 'z') {
                    state = 1;
                } else if (ch >= 'A' && ch <= 'Z') {
                    state = 2;
                } else if (ch == '"') {
                    state = 3;
                }
                break;
            case 1:
                if (ch >= 'a' && ch <= 'z') {
                    state = 1;
                } else if (ch >= 'A' && ch <= 'Z') {
                    state = 2;
                } else if (ch == '"') {
                    state = 3;
                } else if (ch == ')') {
                    state = 4;
                }
                break;
            case 2:
                if (ch >= 'a' && ch <= 'z') {
                    state = 1;
                } else if (ch >= 'A' && ch <= 'Z') {
                    state = 2;
                } else if (ch == '"') {
                    state = 3;
                } else if (ch == ')') {
                    state = 4;
                }
                break;
            case 3:
                if (ch == '"') {
                    state = 0;
                }
                break;
            case 4:
                if (ch == ')') {
                    state = 0;
                }
                break;
        }
    }

    printf("State: %d\n", state);
}

int main() {
    char str[] = "\"abc\" (123)";
    parser(str);

    return 0;
}