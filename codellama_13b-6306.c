//Code Llama-13B DATASET v1.0 Category: Natural Language Date Converter ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 100

// Function prototypes
void prompt_for_date(char *date_string);
void convert_date_to_natural_language(char *date_string, char *natural_language_string);

int main() {
  char date_string[MAX_BUFFER_SIZE];
  char natural_language_string[MAX_BUFFER_SIZE];

  prompt_for_date(date_string);
  convert_date_to_natural_language(date_string, natural_language_string);
  printf("%s\n", natural_language_string);

  return 0;
}

void prompt_for_date(char *date_string) {
  printf("Enter a date (mm/dd/yyyy): ");
  scanf("%s", date_string);
}

void convert_date_to_natural_language(char *date_string, char *natural_language_string) {
  char *months[] = { "January", "February", "March", "April", "May", "June", "July", "August", "September", "October", "November", "December" };
  char *days[] = { "Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday" };
  char *suffix[] = { "st", "nd", "rd", "th" };

  int month, day, year;
  sscanf(date_string, "%d/%d/%d", &month, &day, &year);

  strcpy(natural_language_string, days[day % 7]);
  strcat(natural_language_string, " ");
  strcat(natural_language_string, months[month - 1]);
  strcat(natural_language_string, " ");
  strcat(natural_language_string, suffix[day % 10]);
  strcat(natural_language_string, " ");
  strcat(natural_language_string, itoa(year, 4));
}

void itoa(int value, char *buffer) {
  int i = 0;
  while (value > 0) {
    buffer[i++] = '0' + (value % 10);
    value /= 10;
  }
  buffer[i] = '\0';
}