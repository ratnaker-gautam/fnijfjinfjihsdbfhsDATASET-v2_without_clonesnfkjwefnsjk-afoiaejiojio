//Falcon-180B DATASET v1.0 Category: Natural Language Date Converter ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>
#include <locale.h>
#include <wchar.h>
#include <wctype.h>

#define MAX_BUFFER_SIZE 100
#define DAYS_IN_WEEK 7
#define MONTHS_IN_YEAR 12

typedef struct {
    int day;
    int month;
    int year;
} Date;

void parse_date(const char* input, Date* date) {
    char* token = strtok(input, " ");
    if (token == NULL) {
        printf("Invalid date format\n");
        exit(1);
    }
    date->day = atoi(token);

    token = strtok(NULL, " ");
    if (token == NULL || strcmp(token, "of")!= 0) {
        printf("Invalid date format\n");
        exit(1);
    }

    token = strtok(NULL, " ");
    if (token == NULL) {
        printf("Invalid date format\n");
        exit(1);
    }
    date->month = atoi(token);

    token = strtok(NULL, " ");
    if (token == NULL || strcmp(token, ",")!= 0) {
        printf("Invalid date format\n");
        exit(1);
    }

    token = strtok(NULL, " ");
    if (token == NULL) {
        printf("Invalid date format\n");
        exit(1);
    }
    date->year = atoi(token);
}

void print_date(const Date* date) {
    printf("%d/%d/%d\n", date->day, date->month, date->year);
}

int main() {
    setlocale(LC_ALL, "");
    char input[MAX_BUFFER_SIZE];
    printf("Enter a date (dd/mm/yyyy): ");
    fgets(input, MAX_BUFFER_SIZE, stdin);

    Date date;
    parse_date(input, &date);

    time_t timestamp = mktime(&(struct tm){0, 0, 0, date.day, date.month - 1, date.year - 1900, 0, 0, -1});
    if (timestamp == -1) {
        printf("Invalid date\n");
        return 1;
    }

    struct tm* tm = localtime(&timestamp);
    char buffer[100];
    strftime(buffer, sizeof(buffer), "%A, %B %d, %Y", tm);
    printf("Formatted date: %s\n", buffer);

    return 0;
}