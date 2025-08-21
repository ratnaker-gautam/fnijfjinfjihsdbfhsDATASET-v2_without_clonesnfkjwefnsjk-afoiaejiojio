//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: mathematical
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Function to count the number of newlines in a string
int count_newlines(char *str) {
  int count = 0;
  for (size_t i = 0; i < strlen(str); i++) {
    if (str[i] == '\n') count++;
  }
  return count;
}

// Function to remove extra whitespaces and newlines
void clean_html(char *html) {
  char *ptr = html;
  while (*ptr != '\0') {
    if (*ptr == ' ') {
      while (*(ptr + 1) == ' ') {
        ptr++;
      }
      *ptr = '\0';
    } else if (*ptr == '\n') {
      int count = count_newlines(ptr);
      if (count > 1) {
        while (count-- > 0) {
          ptr++;
        }
      }
      *ptr = '\0';
    } else {
      ptr++;
    }
  }
}

// Function to beautify HTML code
void html_beautifier(char *html) {
  clean_html(html);
  
  // Iterate through the HTML code and apply formatting rules
  for (size_t i = 0; i < strlen(html); i++) {
    char current = html[i];
    if (current == '<') {
      // Check for opening tags
      if (html[i + 1] == '/') {
        // Close tag found, move to next character
        i++;
        continue;
      }
      // Check for self-closing tags
      if (html[i + 1] == '!' && html[i + 2] == '>' && html[i + 3] == '/') {
        // Self-closing tag found, move to next character
        i += 3;
        continue;
      }
      // Check for opening tag
      if (html[i + 1] != '>') {
        // Opening tag found, start of formatting
        char *tag = html + i;
        size_t j = 0;
        while (html[j] != '>') {
          if (html[j] == ' ') {
            j++;
          }
          tag[j] = html[j];
          j++;
        }
        tag[j] = '\0';
        
        // Apply formatting rules
        if (strcmp(tag, "b") == 0) {
          html[i] = '<b>';
        } else if (strcmp(tag, "i") == 0) {
          html[i] = '<i>';
        } else if (strcmp(tag, "u") == 0) {
          html[i] = '<u>';
        } else if (strcmp(tag, "s") == 0) {
          html[i] = '<s>';
        } else if (strcmp(tag, "strike") == 0) {
          html[i] = '<strike>';
        } else if (strcmp(tag, "font") == 0) {
          html[i] = '<font>';
        } else if (strcmp(tag, "p") == 0) {
          html[i] = '<p>';
        } else if (strcmp(tag, "br") == 0) {
          html[i] = '<br>';
        } else if (strcmp(tag, "img") == 0) {
          html[i] = '<img>';
        } else {
          html[i] = '<';
        }
      }
    }
  }
}

int main() {
  char html[] = "<b>This is a <u>test</u> of the beautifier</b>";
  html_beautifier(html);
  printf("%s\n", html);
  return 0;
}