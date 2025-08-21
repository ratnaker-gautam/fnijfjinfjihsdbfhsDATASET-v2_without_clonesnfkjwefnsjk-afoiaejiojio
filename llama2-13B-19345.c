//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: retro
//! html-beautifier.c - A retro-style HTML beautifier program in C

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_HTML_LEN 1024
#define MAX_LINE_LEN 80

// Function to print a pretty newline
void print_newline(void) {
  printf("\n");
  printf("                                                             ");
}

// Function to print a pretty tab
void print_tab(int num_spaces) {
  for (int i = 0; i < num_spaces; i++) {
    printf(" ");
  }
}

// Function to print an HTML element
void print_element(const char* name, const char* attr) {
  printf("<%s", name);
  if (attr != NULL) {
    printf(" %s", attr);
  }
  printf(">");
  print_newline();
}

// Function to print HTML content
void print_content(const char* content) {
  int len = strlen(content);
  int i = 0;

  while (i < len) {
    // Check if we're at the end of a line
    if (content[i] == '\n') {
      // Print a newline and move to the next line
      print_newline();
      i++;
      continue;
    }

    // Check if we're at the end of a tag
    if (content[i] == '>') {
      // Print a newline and move to the next line
      print_newline();
      i++;
      continue;
    }

    // Print the current character
    printf("%c", content[i]);

    // Move to the next character
    i++;
  }

  // Print a newline to end the element
  print_newline();
}

// Function to beautify HTML
void beautify_html(const char* html) {
  // Initialize variables
  int line_num = 1;
  int tab_num = 0;
  int current_element = 0;

  // Parse the HTML content
  for (int i = 0; i < strlen(html); i++) {
    // Check if we're at the start of a new line
    if (html[i] == '\n') {
      // Increment the line number and reset the tab number
      line_num++;
      tab_num = 0;

      // Check if we're inside an element
      if (current_element != 0) {
        // Print the closing tag for the current element
        printf("</%s>", current_element);
        current_element = 0;
      }

      // Print a newline and move to the next line
      print_newline();
      continue;
    }

    // Check if we're inside an element
    if (current_element != 0) {
      // Print the current character inside the element
      printf("%c", html[i]);
      continue;
    }

    // Check if we're at the start of an element
    if (html[i] == '<') {
      // Print the starting tag for the current element
      printf("<%s", html[i + 1]);
      current_element = html[i + 1];
      i++;
      continue;
    }

    // Print the current character
    printf("%c", html[i]);
  }

  // Print the closing tag for the current element
  if (current_element != 0) {
    printf("</%s>", current_element);
  }
}

int main(void) {
  // Get the input HTML content from the user
  printf("Enter the HTML content to be beautified: ");
  char html[MAX_HTML_LEN];
  fgets(html, MAX_HTML_LEN, stdin);

  // Beautify the HTML content
  beautify_html(html);

  return 0;
}