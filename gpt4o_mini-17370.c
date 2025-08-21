//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <ctype.h>

#define MAX_EXPRESSIONS 10
#define MAX_LENGTH 100

typedef struct {
    char expression[MAX_LENGTH];
    int result;
} Expression;

void* parse_expression(void* arg) {
    Expression* exp = (Expression*)arg;
    char* ptr = exp->expression;
    exp->result = 0;
    char operator = '+';
    
    while (*ptr != '\0') {
        if (isspace(*ptr)) {
            ptr++;
            continue;
        }

        int number = 0;
        while (isdigit(*ptr)) {
            number = number * 10 + (*ptr - '0');
            ptr++;
        }

        if (operator == '+') {
            exp->result += number;
        } else if (operator == '-') {
            exp->result -= number;
        } else if (operator == '*') {
            exp->result *= number;
        } else if (operator == '/') {
            if (number != 0) {
                exp->result /= number;
            } else {
                fprintf(stderr, "Error: Division by zero in expression '%s'\n", exp->expression);
                exp->result = 0; // Set to zero on error
            }
        }

        while (*ptr == '+' || *ptr == '-' || *ptr == '*' || *ptr == '/') {
            operator = *ptr;
            ptr++;
        }
    }

    return NULL;
}

int main(void) {
    pthread_t threads[MAX_EXPRESSIONS];
    Expression expressions[MAX_EXPRESSIONS];
    int expression_count = 0;

    printf("Enter arithmetic expressions (max %d). Type 'exit' to finish:\n", MAX_EXPRESSIONS);
    while (expression_count < MAX_EXPRESSIONS) {
        printf("Expression %d: ", expression_count + 1);
        fgets(expressions[expression_count].expression, MAX_LENGTH, stdin);
        
        // Remove trailing newline
        expressions[expression_count].expression[strcspn(expressions[expression_count].expression, "\n")] = '\0';
        
        if (strcmp(expressions[expression_count].expression, "exit") == 0) {
            break;
        }
        
        pthread_create(&threads[expression_count], NULL, parse_expression, &expressions[expression_count]);
        expression_count++;
    }

    // Wait for all threads to complete
    for (int i = 0; i < expression_count; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("\nResults of expressions:\n");
    for (int i = 0; i < expression_count; i++) {
        printf("Expression: %s = %d\n", expressions[i].expression, expressions[i].result);
    }

    return 0;
}