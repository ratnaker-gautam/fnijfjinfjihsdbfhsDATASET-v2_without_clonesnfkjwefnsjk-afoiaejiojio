//Code Llama-13B DATASET v1.0 Category: Natural Language Date Converter ; Style: Sherlock Holmes
/*
 * Natural Language Date Converter
 * A Sherlock Holmes-style program to convert dates from natural language to standard format
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main() {
  char input[100];
  char output[100];
  char *ptr;

  printf("Enter a natural language date: ");
  fgets(input, 100, stdin);

  // Remove newline character from input
  input[strcspn(input, "\n")] = '\0';

  // Convert date to standard format
  if (strstr(input, "January") != NULL) {
    ptr = strstr(input, "January");
    sprintf(output, "01-%s", ptr + 7);
  } else if (strstr(input, "February") != NULL) {
    ptr = strstr(input, "February");
    sprintf(output, "02-%s", ptr + 8);
  } else if (strstr(input, "March") != NULL) {
    ptr = strstr(input, "March");
    sprintf(output, "03-%s", ptr + 5);
  } else if (strstr(input, "April") != NULL) {
    ptr = strstr(input, "April");
    sprintf(output, "04-%s", ptr + 5);
  } else if (strstr(input, "May") != NULL) {
    ptr = strstr(input, "May");
    sprintf(output, "05-%s", ptr + 3);
  } else if (strstr(input, "June") != NULL) {
    ptr = strstr(input, "June");
    sprintf(output, "06-%s", ptr + 4);
  } else if (strstr(input, "July") != NULL) {
    ptr = strstr(input, "July");
    sprintf(output, "07-%s", ptr + 4);
  } else if (strstr(input, "August") != NULL) {
    ptr = strstr(input, "August");
    sprintf(output, "08-%s", ptr + 6);
  } else if (strstr(input, "September") != NULL) {
    ptr = strstr(input, "September");
    sprintf(output, "09-%s", ptr + 9);
  } else if (strstr(input, "October") != NULL) {
    ptr = strstr(input, "October");
    sprintf(output, "10-%s", ptr + 7);
  } else if (strstr(input, "November") != NULL) {
    ptr = strstr(input, "November");
    sprintf(output, "11-%s", ptr + 8);
  } else if (strstr(input, "December") != NULL) {
    ptr = strstr(input, "December");
    sprintf(output, "12-%s", ptr + 8);
  } else {
    strcpy(output, "Invalid date");
  }

  printf("Standard format date: %s\n", output);

  return 0;
}