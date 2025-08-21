//Falcon2-11B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: grateful
#include <stdio.h>
#include <math.h>

#define MAX_LENGTH 100

int main() {
    char input[MAX_LENGTH];
    int i = 0;

    printf("Enter an expression: ");
    fgets(input, MAX_LENGTH, stdin);

    char *exp = strtok(input, " ");

    while(exp!= NULL){
        switch (exp[0]) {
            case '+':
                exp = strtok(NULL, " ");
                printf("%s + ", exp);
                exp = strtok(NULL, " ");
                printf("%s = %d\n", exp, atoi(exp));
                break;
            case '-':
                exp = strtok(NULL, " ");
                printf("%s - ", exp);
                exp = strtok(NULL, " ");
                printf("%s = %d\n", exp, atoi(exp));
                break;
            case '*':
                exp = strtok(NULL, " ");
                printf("%s * ", exp);
                exp = strtok(NULL, " ");
                printf("%s = %d\n", exp, atoi(exp));
                break;
            case '/':
                exp = strtok(NULL, " ");
                printf("%s / ", exp);
                exp = strtok(NULL, " ");
                printf("%s = %d\n", exp, atoi(exp));
                break;
            case '^':
                exp = strtok(NULL, " ");
                printf("%s ^ ", exp);
                exp = strtok(NULL, " ");
                printf("%s = %d\n", exp, pow(atoi(exp), atoi(exp)));
                break;
            default:
                printf("Unknown operator '%s'\n", exp);
                break;
        }
        exp = strtok(NULL, " ");
    }

    return 0;
}