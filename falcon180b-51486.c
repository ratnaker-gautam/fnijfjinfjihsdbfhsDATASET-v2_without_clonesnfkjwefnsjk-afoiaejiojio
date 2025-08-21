//Falcon-180B DATASET v1.0 Category: Natural Language Date Converter ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_DATE_LENGTH 100

// Function to convert a string to uppercase
void strtoupper(char* str) {
    int len = strlen(str);
    for (int i = 0; i < len; i++) {
        str[i] = toupper(str[i]);
    }
}

// Function to validate a date string
int validate_date(char* date_str) {
    strtoupper(date_str);
    int len = strlen(date_str);
    if (len!= 8) {
        return 0;
    }
    if (date_str[2]!= '/' || date_str[5]!= '/') {
        return 0;
    }
    if (!isdigit(date_str[0]) ||!isdigit(date_str[1]) ||!isdigit(date_str[3]) ||!isdigit(date_str[4]) ||!isdigit(date_str[6]) ||!isdigit(date_str[7])) {
        return 0;
    }
    int day = atoi(date_str + 0);
    int month = atoi(date_str + 3);
    int year = atoi(date_str + 6);
    if (month < 1 || month > 12) {
        return 0;
    }
    if (day < 1 || day > 31) {
        return 0;
    }
    if (year < 1900 || year > 2100) {
        return 0;
    }
    return 1;
}

// Function to convert a date string to a time_t value
time_t strtotime(char* date_str) {
    struct tm tm;
    memset(&tm, 0, sizeof(tm));
    tm.tm_year = atoi(date_str + 6) - 1900;
    tm.tm_mon = atoi(date_str + 3) - 1;
    tm.tm_mday = atoi(date_str);
    return mktime(&tm);
}

// Function to convert a time_t value to a date string
void timetostr(time_t t, char* date_str) {
    struct tm* tm = localtime(&t);
    strftime(date_str, MAX_DATE_LENGTH, "%Y/%m/%d", tm);
}

// Function to print a date string
void print_date(char* date_str) {
    printf("%s\n", date_str);
}

// Function to print an error message
void print_error(char* msg) {
    printf("Error: %s\n", msg);
}

// Asynchronous function to convert a date string
void convert_date(char* date_str) {
    if (!validate_date(date_str)) {
        print_error("Invalid date format");
        return;
    }
    time_t t = strtotime(date_str);
    char date_str_out[MAX_DATE_LENGTH];
    timetostr(t, date_str_out);
    print_date(date_str_out);
}

int main() {
    char date_str[MAX_DATE_LENGTH];
    printf("Enter a date in YYYY/MM/DD format: ");
    scanf("%s", date_str);
    pthread_t thread_id;
    pthread_create(&thread_id, NULL, (void*)convert_date, (void*)date_str);
    pthread_join(thread_id, NULL);
    return 0;
}