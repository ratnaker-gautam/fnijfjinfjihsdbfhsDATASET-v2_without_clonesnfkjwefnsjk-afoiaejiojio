//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

void parse_c_syntax(char *source) {
    int state = 0;
    char current_symbol = '\0';
    char previous_symbol = '\0';

    for (int i = 0; source[i] != '\0'; i++) {
        current_symbol = source[i];

        switch (state) {
            case 0:
                if (current_symbol == '{' || current_symbol == '(') {
                    state = 1;
                } else if (current_symbol == ')') {
                    state = 2;
                } else if (current_symbol == ';') {
                    state = 3;
                } else if (current_symbol == '}') {
                    state = 4;
                }
                break;
            case 1:
                if (current_symbol == '}') {
                    state = 0;
                } else if (current_symbol == ',') {
                    state = 2;
                }
                break;
            case 2:
                if (current_symbol == ')') {
                    state = 0;
                } else if (current_symbol == ';') {
                    state = 3;
                }
                break;
            case 3:
                if (current_symbol == '{') {
                    state = 1;
                } else if (current_symbol == '}') {
                    state = 0;
                }
                break;
            case 4:
                if (current_symbol == '}') {
                    state = 0;
                }
                break;
        }

        previous_symbol = current_symbol;
    }

    if (state == 0) {
        printf("Syntax error!\n");
    } else {
        printf("Syntax ok.\n");
    }
}

int main() {
    char source[] = "{int a = 10; }";
    parse_c_syntax(source);

    return 0;
}