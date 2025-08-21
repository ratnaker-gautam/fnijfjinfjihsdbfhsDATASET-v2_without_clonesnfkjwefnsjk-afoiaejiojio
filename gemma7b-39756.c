//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER 1024

int main() {
    char buffer[MAX_BUFFER];
    int line_number = 0;
    int state = 0;

    printf("Enter C syntax code: ");
    fgets(buffer, MAX_BUFFER, stdin);

    for (int i = 0; buffer[i] != '\0'; i++) {
        switch (state) {
            case 0:
                if (buffer[i] == '{' || buffer[i] == '[') {
                    state = 1;
                } else if (buffer[i] == ';') {
                    state = 2;
                } else if (buffer[i] == ')') {
                    state = 3;
                }
                break;
            case 1:
                if (buffer[i] == '}') {
                    state = 0;
                } else if (buffer[i] == '[') {
                    state = 2;
                }
                break;
            case 2:
                if (buffer[i] == '}') {
                    state = 0;
                } else if (buffer[i] == ';') {
                    state = 3;
                }
                break;
            case 3:
                if (buffer[i] == ')') {
                    state = 0;
                }
                break;
        }

        line_number++;
    }

    printf("Number of lines: %d\n", line_number);

    return 0;
}