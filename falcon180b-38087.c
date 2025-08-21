//Falcon-180B DATASET v1.0 Category: Error handling ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ERRORS 100
#define ERROR_MSG_LEN 256

// Struct to hold error information
typedef struct {
    char message[ERROR_MSG_LEN];
    int line_number;
    int column_number;
} Error;

// Function to print error message
void print_error(Error error) {
    printf("Error: %s\n", error.message);
    printf("Line %d, Column %d\n", error.line_number, error.column_number);
}

// Function to add error to error list
void add_error(Error* errors, int* num_errors, Error new_error) {
    if(*num_errors >= MAX_ERRORS) {
        print_error(new_error);
        exit(1);
    }
    errors[*num_errors] = new_error;
    (*num_errors)++;
}

// Function to check if input is valid integer
int is_valid_int(const char* input) {
    int len = strlen(input);
    for(int i=0; i<len; i++) {
        if(!isdigit(input[i])) {
            return 0;
        }
    }
    return 1;
}

// Function to parse integer from input
int parse_int(const char* input) {
    return atoi(input);
}

// Function to get next token from input
char* get_next_token(char** input) {
    char* token = *input;
    while(*token!= '\0' &&!isspace(*token)) {
        token++;
    }
    if(*token!= '\0') {
        *token = '\0';
        token++;
    }
    *input = token;
    return token;
}

// Function to evaluate expression
int evaluate_expression(const char* expression) {
    int result = 0;
    char* token = strtok(expression, " ");
    while(token!= NULL) {
        if(is_valid_int(token)) {
            result += parse_int(token);
        } else {
            add_error(NULL, NULL, (Error){"Invalid token in expression", 0, 0});
        }
        token = get_next_token(&expression);
    }
    return result;
}

int main() {
    char input[1024];
    while(fgets(input, 1024, stdin)!= NULL) {
        char* expression = input;
        while(*expression!= '\0') {
            expression = get_next_token(&expression);
            if(is_valid_int(expression)) {
                int result = evaluate_expression(expression);
                printf("%d\n", result);
            }
        }
    }
    return 0;
}