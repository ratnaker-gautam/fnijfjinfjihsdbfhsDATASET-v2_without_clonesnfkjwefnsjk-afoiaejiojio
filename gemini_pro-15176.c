//GEMINI-pro DATASET v1.0 Category: Recursive ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOLD_ON "\e[1m"
#define BOLD_OFF "\e[0m"

void print_bold(char *s) {
  printf("%s%s%s", BOLD_ON, s, BOLD_OFF);
}

void print_bold_line(char *s) {
  print_bold(s);
  printf("\n");
}

void print_bold_heading(char *s) {
  print_bold_line("======================================================");
  print_bold_line(s);
  print_bold_line("======================================================");
}

void print_bold_subheading(char *s) {
  print_bold_line("------------------------------------------------------");
  print_bold_line(s);
  print_bold_line("------------------------------------------------------");
}

void print_bold_list(char **list, int length) {
  for (int i = 0; i < length; i++) {
    print_bold_line(list[i]);
  }
}

int main() {
  print_bold_heading("Recursive C Program");

  char *list[] = {
    "This is a recursive C program.",
    "It uses recursion to print out a list of items.",
    "The list is printed in a bold font.",
    "The program demonstrates the power of recursion.",
    "Recursion is a powerful tool that can be used to solve a wide variety of problems.",
    "It is a technique that allows a function to call itself.",
    "This can be used to create complex patterns and structures.",
    "Recursion is a valuable tool for any programmer to have in their toolkit."
  };

  int length = sizeof(list) / sizeof(list[0]);

  print_bold_subheading("List of Items");
  print_bold_list(list, length);

  return 0;
}