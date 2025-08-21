//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: standalone
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

int main() {
    char input[100];
    char *token;
    char *delimiter = " ";
    int i = 0;
    int j = 0;
    int k = 0;
    int l = 0;
    int m = 0;
    int n = 0;
    int o = 0;
    int p = 0;
    int q = 0;
    int r = 0;
    int s = 0;
    int t = 0;
    int u = 0;
    int v = 0;
    int w = 0;
    int x = 0;
    int y = 0;
    int z = 0;

    printf("Enter your expression: ");
    fgets(input, 100, stdin);

    token = strtok(input, delimiter);

    while (token!= NULL) {
        if (isdigit(token[0])) {
            printf("%s", token);
        } else {
            switch (token[0]) {
                case '+':
                    printf(" + ");
                    break;
                case '-':
                    printf(" - ");
                    break;
                case '*':
                    printf(" * ");
                    break;
                case '/':
                    printf(" / ");
                    break;
                case '^':
                    printf(" ^ ");
                    break;
                case '(':
                    printf(" ( ");
                    break;
                case ')':
                    printf(" ) ");
                    break;
                case '=':
                    printf(" = ");
                    break;
                case '.':
                    printf(". ");
                    break;
                case ',':
                    printf(", ");
                    break;
                default:
                    printf("%s", token);
            }
        }
        token = strtok(NULL, delimiter);
    }

    return 0;
}