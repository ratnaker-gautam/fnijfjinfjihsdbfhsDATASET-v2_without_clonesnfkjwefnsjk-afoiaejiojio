//GEMINI-pro DATASET v1.0 Category: Syntax parsing ; Style: excited
#include <stdio.h>
#include <stdlib.h>

// Our very own, custom-made syntax parser! Brace yourself for excitement!

// Function declarations, setting the stage for our parsing adventure:
void parse_expression(char *expr);
int parse_integer(char *expr);
char *parse_identifier(char *expr);

// The main event, where the parsing magic happens!
int main() {
    // Get ready to parse an expression, buckle up!
    char *expression = "x + 2 * (y + 3)";

    // Let's dive right in and parse that expression!
    parse_expression(expression);

    return 0; // Mission accomplished, we're done parsing!
}

// Parsing an expression? We're all over it!
void parse_expression(char *expr) {
    // Parsing integers, a piece of cake!
    int num1 = parse_integer(expr);

    // Move on to the next character, keeping our eyes peeled!
    expr++;

    // Time to look for operators, the backbone of any expression!
    char operator = *expr;

    // Another integer to add to the mix, let's get it!
    int num2 = parse_integer(expr + 2);

    // Display the results, let's see what we've got!
    printf("Expression: %d %c %d\n", num1, operator, num2);
}

// Parsing integers, a walk in the park!
int parse_integer(char *expr) {
    int result = 0; // Starting fresh, accumulating the integer as we go!

    // Looping through digits, building up that integer!
    while (*expr >= '0' && *expr <= '9') {
        result *= 10; // Shifting the digits to the left, making room for the new one!
        result += *expr - '0'; // Adding the digit to the result, converting it from ASCII to an actual number!
        expr++; // Moving forward, one character at a time!
    }

    // We've got the integer, returning it with pride!
    return result;
}

// Parsing identifiers, capturing those variable names!
char *parse_identifier(char *expr) {
    char *start = expr; // Marking the beginning of the identifier!

    // Looping through characters, finding the end of the identifier!
    while (*expr >= 'a' && *expr <= 'z') {
        expr++; // Moving forward, one character at a time!
    }

    // Time to extract that identifier, nice and clean!
    int length = expr - start; // Calculating the length of the identifier!
    char *identifier = malloc(length + 1); // Allocating memory for the identifier, one character at a time!
    strncpy(identifier, start, length); // Copying the identifier into our allocated memory!
    identifier[length] = '\0'; // Adding that null-terminator, wrapping it up!

    // Returning the parsed identifier, ready for action!
    return identifier;
}