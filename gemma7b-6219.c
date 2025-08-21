//Gemma-7B DATASET v1.0 Category: Natural Language Date Converter ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_DATE_LEN 20

typedef struct Date {
  int day;
  int month;
  int year;
} Date;

Date parse_date(char *date_str) {
  Date date;
  char *token;
  char *month_str;

  date.day = atoi(strtok(date_str, "/"));
  token = strtok(NULL, "/");
  month_str = strtok(NULL, "/");
  date.month = atoi(month_str);
  date.year = atoi(strtok(NULL, "/"));

  return date;
}

char *format_date(Date date) {
  char *date_str;

  date_str = malloc(MAX_DATE_LEN);
  snprintf(date_str, MAX_DATE_LEN, "%d/%d/%d", date.day, date.month, date.year);

  return date_str;
}

int main() {
  Date date;
  char *date_str;

  date.day = 15;
  date.month = 8;
  date.year = 2023;

  date_str = format_date(date);

  printf("%s\n", date_str);

  free(date_str);

  return 0;
}