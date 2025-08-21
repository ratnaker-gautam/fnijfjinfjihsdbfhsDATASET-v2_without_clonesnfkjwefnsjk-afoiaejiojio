//Falcon-180B DATASET v1.0 Category: Natural Language Date Converter ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

struct Date {
    int day;
    int month;
    int year;
};

void printDate(struct Date date) {
    printf("%d-%d-%d\n", date.day, date.month, date.year);
}

struct Date parseDate(char* input) {
    struct Date date = {0};
    char* token = strtok(input, " ");
    if (token == NULL) {
        printf("Invalid input\n");
        exit(1);
    }
    date.day = atoi(token);
    token = strtok(NULL, " ");
    if (token == NULL) {
        printf("Invalid input\n");
        exit(1);
    }
    if (strlen(token)!= 3) {
        printf("Invalid month\n");
        exit(1);
    }
    for (int i = 0; i < strlen(token); i++) {
        if (!isalpha(token[i])) {
            printf("Invalid month\n");
            exit(1);
        }
    }
    date.month = atoi(token);
    token = strtok(NULL, " ");
    if (token == NULL) {
        printf("Invalid input\n");
        exit(1);
    }
    if (strlen(token)!= 4) {
        printf("Invalid year\n");
        exit(1);
    }
    for (int i = 0; i < strlen(token); i++) {
        if (!isdigit(token[i])) {
            printf("Invalid year\n");
            exit(1);
        }
    }
    date.year = atoi(token);
    return date;
}

int main() {
    char input[100];
    printf("Enter a date in the format DD/MM/YYYY: ");
    fgets(input, sizeof(input), stdin);
    struct Date date = parseDate(input);
    printDate(date);
    return 0;
}