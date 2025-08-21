//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 256

int main() {
    char buffer[MAX_BUFFER_SIZE];
    int i = 0;
    int state = 0;
    char current_symbol = '\0';

    printf("Enter a C syntax expression: ");
    scanf("%s", buffer);

    for (i = 0; buffer[i] != '\0'; i++) {
        switch (state) {
            case 0:
                if (buffer[i] == '(') {
                    state = 1;
                    current_symbol = '(';
                } else if (buffer[i] == '{') {
                    state = 2;
                    current_symbol = '{';
                } else if (buffer[i] == '[') {
                    state = 3;
                    current_symbol = '[';
                } else if (buffer[i] == ')') {
                    state = 4;
                    current_symbol = ')';
                } else if (buffer[i] == '}') {
                    state = 5;
                    current_symbol = '}';
                } else if (buffer[i] == ']') {
                    state = 6;
                    current_symbol = ']';
                } else if (buffer[i] == '"') {
                    state = 7;
                    current_symbol = '"';
                } else if (buffer[i] == '/') {
                    state = 8;
                    current_symbol = '/';
                } else if (buffer[i] == '+') {
                    state = 9;
                    current_symbol = '+';
                } else if (buffer[i] == '-') {
                    state = 10;
                    current_symbol = '-';
                } else if (buffer[i] == '*') {
                    state = 11;
                    current_symbol = '*';
                } else if (buffer[i] == '&') {
                    state = 12;
                    current_symbol = '&';
                } else if (buffer[i] == '|') {
                    state = 13;
                    current_symbol = '|';
                } else if (buffer[i] == '=') {
                    state = 14;
                    current_symbol = '=';
                } else if (buffer[i] == '<') {
                    state = 15;
                    current_symbol = '<';
                } else if (buffer[i] == '>') {
                    state = 16;
                    current_symbol = '>';
                } else if (buffer[i] == ',') {
                    state = 17;
                    current_symbol = ',';
                } else if (buffer[i] == ';') {
                    state = 18;
                    current_symbol = ';';
                } else {
                    printf("Error: Invalid syntax.\n");
                    return 1;
                }
                break;
            case 1:
                if (buffer[i] == ')') {
                    state = 0;
                    printf("Symbol: %c\n", current_symbol);
                } else {
                    printf("Error: Expected closing parenthesis.\n");
                    return 1;
                }
                break;
            case 2:
                if (buffer[i] == '}') {
                    state = 0;
                    printf("Symbol: %c\n", current_symbol);
                } else {
                    printf("Error: Expected closing brace.\n");
                    return 1;
                }
                break;
            case 3:
                if (buffer[i] == ']') {
                    state = 0;
                    printf("Symbol: %c\n", current_symbol);
                } else {
                    printf("Error: Expected closing square bracket.\n");
                    return 1;
                }
                break;
            case 4:
                if (buffer[i] == ')') {
                    state = 0;
                    printf("Symbol: %c\n", current_symbol);
                } else {
                    printf("Error: Expected closing parenthesis.\n");
                    return 1;
                }
                break;
            case 5:
                if (buffer[i] == '}') {
                    state = 0;
                    printf("Symbol: %c\n", current_symbol);
                } else {
                    printf("Error: Expected closing brace.\n");
                    return 1;
                }
                break;
            case 6:
                if (buffer[i] == ']') {
                    state = 0;
                    printf("Symbol: %c\n", current_symbol);
                } else {
                    printf("Error: Expected closing square bracket.\n");
                    return 1;
                }
                break;
            case 7:
                if (buffer[i] == '"') {
                    state = 0;
                    printf("Symbol: %c\n", current_symbol);
                } else {
                    printf("Error: Expected closing quotation mark.\n");
                    return 1;
                }
                break;
            case 8:
                if (buffer[i] == '/') {
                    state = 0;
                    printf("Symbol: %c\n", current_symbol);
                } else {
                    printf("Error: Expected closing slash.\n");
                    return 1;
                }
                break;
            case 9:
                if (buffer[i] == '+') {
                    state = 0;
                    printf("Symbol: %c\n", current_symbol);
                } else {
                    printf("Error: Expected closing '+'.\n");
                    return 1;
                }
                break;
            case 10:
                if (buffer[i] == '-') {
                    state = 0;
                    printf("Symbol: %c\n", current_symbol);
                } else {
                    printf("Error: Expected closing '-'.\n");
                    return 1;
                }
                break;
            case 11:
                if (buffer[i] == '*') {
                    state = 0;
                    printf("Symbol: %c\n", current_symbol);
                } else {
                    printf("Error: Expected closing asterisk.\n");
                    return 1;
                }
                break;
            case 12:
                if (buffer[i] == '&') {
                    state = 0;
                    printf("Symbol: %c\n", current_symbol);
                } else {
                    printf("Error: Expected closing '&'.\n");
                    return 1;
                }
                break;
            case 13:
                if (buffer[i] == '|') {
                    state = 0;
                    printf("Symbol: %c\n", current_symbol);
                } else {
                    printf("Error: Expected closing pipe.\n");
                    return 1;
                }
                break;
            case 14:
                if (buffer[i] == '=') {
                    state = 0;
                    printf("Symbol: %c\n", current_symbol);
                } else {
                    printf("Error: Expected closing '='.\n");
                    return 1;
                }
                break;
            case 15:
                if (buffer[i] == '<') {
                    state = 0;
                    printf("Symbol: %c\n", current_symbol);
                } else {
                    printf("Error: Expected closing '<'.\n");
                    return 1;
                }
                break;
            case 16:
                if (buffer[i] == '>') {
                    state = 0;
                    printf("Symbol: %c\n", current_symbol);
                } else {
                    printf("Error: Expected closing '>'.\n");
                    return 1;
                }
                break;
            case 17:
                if (buffer[i] == ',') {
                    state = 0;
                    printf("Symbol: %c\n", current_symbol);
                } else {
                    printf("Error: Expected closing comma.\n");
                    return 1;
                }
                break;
            case 18:
                if (buffer[i] == ';') {
                    state = 0;
                    printf("Symbol: %c\n", current_symbol);
                } else {
                    printf("Error: Expected closing semicolon.\n");
                    return 1;
                }
                break;
            default:
                break;
        }
    }

    return 0;
}