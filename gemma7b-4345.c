//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void parse_expression(char **expr);
void parse_term(char **expr);
void parse_factor(char **expr);

int main()
{
    char *expr = "10 + 20 * 30";
    parse_expression(&expr);
    printf("The parsed expression is: %s", expr);
    return 0;
}

void parse_expression(char **expr)
{
    parse_term(expr);
    while (*expr)
    {
        if (*expr == '+')
        {
            *expr++ = '\0';
            parse_term(expr);
        }
        else if (*expr == '-')
        {
            *expr++ = '\0';
            parse_term(expr);
        }
    }
}

void parse_term(char **expr)
{
    parse_factor(expr);
    while (*expr)
    {
        if (*expr == '*')
        {
            *expr++ = '\0';
            parse_factor(expr);
        }
        else if (*expr == '/')
        {
            *expr++ = '\0';
            parse_factor(expr);
        }
    }
}

void parse_factor(char **expr)
{
    if (**expr >= 'a' && **expr <= 'z')
    {
        *expr++ = '\0';
    }
    else if (**expr >= '0' && **expr <= '9')
    {
        *expr++ = '\0';
    }
    else if (*expr == '(')
    {
        *expr++ = '\0';
        parse_expression(expr);
        *expr = ')';
    }
}