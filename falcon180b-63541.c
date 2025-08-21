//Falcon-180B DATASET v1.0 Category: Natural Language Date Converter ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <locale.h>

#define MAX_INPUT_LENGTH 100
#define MIN_YEAR 1582
#define MAX_YEAR 9999

typedef struct {
    int day;
    int month;
    int year;
} Date;

void setLocale(void) {
    setlocale(LC_ALL, "");
}

int getInt(char *str) {
    int num = 0;
    while (*str) {
        if (!isdigit(*str)) {
            return -1;
        }
        num = num * 10 + (*str - '0');
        str++;
    }
    return num;
}

char *getDateString(Date date) {
    static char buf[20];
    sprintf(buf, "%d/%d/%d", date.day, date.month, date.year);
    return buf;
}

int main(int argc, char *argv[]) {
    Date date;
    char input[MAX_INPUT_LENGTH];
    int len;
    setLocale();
    printf("Enter a date in the format DD/MM/YYYY: ");
    fgets(input, MAX_INPUT_LENGTH, stdin);
    len = strlen(input);
    if (len!= 10 || input[2]!= '/' || input[5]!= '/') {
        printf("Invalid date format.\n");
        return 1;
    }
    date.day = getInt(input + 1);
    date.month = getInt(input + 4);
    date.year = getInt(input + 7);
    if (date.day < 1 || date.day > 31 || date.month < 1 || date.month > 12 || date.year < MIN_YEAR || date.year > MAX_YEAR) {
        printf("Invalid date.\n");
        return 1;
    }
    printf("The date %s is %s.\n", input, getDateString(date));
    return 0;
}