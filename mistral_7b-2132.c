//MISTRAL-7B DATASET v1.0 Category: Cat Language Translator ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char op;
    char *meow;
} Operator;

Operator operators[] = {
    {'+', "MEOW MEOW"},
    {'-', "NYA NYA"},
    {'*', "MREOW MREOW"},
    {'/', "PURR PURR"},
    {'=', "MRRR MRRR"},
    {'<', "MIAOW MIAOW"},
    {'>', "HIS HIS"},
    {'&', "GRRR GRRR"},
    {'|', "MROW MROW"},
    {'!', "MEW MEW"},
};

int main() {
    char code[1024];
    char *token;
    int pos = 0;

    printf("Enter your C code:\n");
    fgets(code, sizeof(code), stdin);
    code[strcspn(code, "\n")] = '\0'; // remove newline character

    token = strtok(code, " "); // tokenize the code by space

    while (token != NULL) {
        int i;

        for (i = 0; i < sizeof(operators) / sizeof(Operator); i++) {
            if (token[0] == operators[i].op) { // match operator
                printf("%s ", operators[i].meow);
                break;
            }
        }

        if (i == sizeof(operators) / sizeof(Operator)) { // not an operator
            printf("%s ", token); // print the token as is
        }

        token = strtok(NULL, " "); // move to the next token
    }

    printf("\n");

    return 0;
}