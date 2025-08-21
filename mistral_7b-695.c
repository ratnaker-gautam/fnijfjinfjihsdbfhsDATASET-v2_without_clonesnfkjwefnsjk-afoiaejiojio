//MISTRAL-7B DATASET v1.0 Category: Mortgage Calculator ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE 1024
#define PRINT_LEN 50

void main(void) {
    char line[MAX_LINE];
    char *token;
    int i;
    double principal, interest_rate, years, monthly_payment, total_payment;

    printf("\nInvasive-style Mortgage Calculator\n");
    printf("------------------------------------\n");

    while (fgets(line, MAX_LINE, stdin) != NULL) {
        token = strtok(line, " \t\n");
        if (strcmp(token, "PRINCIPAL:") == 0) {
            token = strtok(NULL, " \t\n");
            principal = atof(token);
            continue;
        }
        if (strcmp(token, "INTEREST_RATE:") == 0) {
            token = strtok(NULL, " \t\n");
            interest_rate = atof(token) / 100.0;
            continue;
        }
        if (strcmp(token, "YEARS:") == 0) {
            token = strtok(NULL, " \t\n");
            years = atof(token);
            break;
        }
    }

    monthly_payment = principal * pow(1 + interest_rate, years) * interest_rate / (1 - pow(1 + interest_rate, -years));
    total_payment = monthly_payment * years * 12;

    printf("\nMortgage Calculation Results:\n");
    printf("------------------------------\n");
    printf("Principal:\t\t%.2f\n", principal);
    printf("Interest Rate:\t%.2f%%\n", interest_rate * 100.0);
    printf("Years:\t\t\t%d\n", (int)years);
    printf("Monthly Payment:\t%.2f\n", monthly_payment);
    printf("Total Payment:\t%.2f\n", total_payment);

    for (i = 0; i < (int)strlen(line); i++) {
        if ((line[i] >= 'A' && line[i] <= 'Z') || (line[i] >= 'a' && line[i] <= 'z')) {
            line[i] = toupper(line[i]);
        }
    }

    printf("\nCleaned Input:\n");
    printf("%s\n", line);
}