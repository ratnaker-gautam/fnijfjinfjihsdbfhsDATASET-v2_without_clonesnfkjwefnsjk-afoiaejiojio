//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: genius
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 1024

int main() {
    char buffer[MAX_BUFFER_SIZE] = "";
    int position = 0;
    char token[MAX_BUFFER_SIZE] = "";
    int token_position = 0;
    int state = 0;
    enum State { START, IDENTIFIER, OPERATOR, NUMBER, STRING, COMMENTS } current_state = START;

    printf("Enter C Syntax: ");
    scanf("%[^\n]%*c", buffer);

    while (buffer[position] != '\0') {
        switch (current_state) {
            case START:
                if (buffer[position] >= 'a' && buffer[position] <= 'z') {
                    current_state = IDENTIFIER;
                    token_position = 0;
                    token[token_position] = buffer[position];
                } else if (buffer[position] >= '0' && buffer[position] <= '9') {
                    current_state = NUMBER;
                    token_position = 0;
                    token[token_position] = buffer[position];
                } else if (buffer[position] == '"') {
                    current_state = STRING;
                    token_position = 0;
                    token[token_position] = buffer[position];
                } else if (buffer[position] == '/' || buffer[position] == '*' || buffer[position] == '%') {
                    current_state = OPERATOR;
                    token_position = 0;
                    token[token_position] = buffer[position];
                } else if (buffer[position] == '#') {
                    current_state = COMMENTS;
                }
                break;
            case IDENTIFIER:
                if (buffer[position] >= 'a' && buffer[position] <= 'z') {
                    token[token_position] = buffer[position];
                    token_position++;
                } else {
                    current_state = START;
                }
                break;
            case OPERATOR:
                if (buffer[position] == '/' || buffer[position] == '*' || buffer[position] == '%') {
                    token[token_position] = buffer[position];
                    token_position++;
                } else {
                    current_state = START;
                }
                break;
            case NUMBER:
                if (buffer[position] >= '0' && buffer[position] <= '9') {
                    token[token_position] = buffer[position];
                    token_position++;
                } else {
                    current_state = START;
                }
                break;
            case STRING:
                if (buffer[position] != '"') {
                    token[token_position] = buffer[position];
                    token_position++;
                } else {
                    current_state = START;
                }
                break;
            case COMMENTS:
                if (buffer[position] != '\n') {
                    // Ignore comments
                } else {
                    current_state = START;
                }
                break;
        }

        position++;
    }

    printf("Tokens: ");
    for (int i = 0; token[i] != '\0'; i++) {
        printf("%s ", token[i]);
    }

    printf("\n");

    return 0;
}