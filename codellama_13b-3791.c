//Code Llama-13B DATASET v1.0 Category: HTML beautifier ; Style: Ada Lovelace
#include <stdio.h>
  #include <string.h>
  #include <stdlib.h>

  void beautify_html(char* html) {
    char* beautified_html = malloc(strlen(html) * sizeof(char));
    char* current_line = malloc(strlen(html) * sizeof(char));
    char* previous_line = malloc(strlen(html) * sizeof(char));
    char* current_word = malloc(strlen(html) * sizeof(char));
    char* previous_word = malloc(strlen(html) * sizeof(char));
    int current_line_num = 1;
    int current_word_num = 1;
    int previous_line_num = 1;
    int previous_word_num = 1;

    while (*html != '\0') {
      if (*html == '<') {
        // Skip over the tag
        html++;
        while (*html != '>') {
          html++;
        }
        html++;
      } else if (*html == '>') {
        // Skip over the closing tag
        html++;
      } else if (*html == ' ') {
        // Skip over the space
        html++;
      } else {
        // Add the word to the current line
        strcpy(current_word, html);
        html += strlen(current_word);
        current_word_num++;
        if (current_word_num > 1) {
          strcat(current_line, " ");
        }
        strcat(current_line, current_word);
      }

      if (current_word_num > 1 && current_line_num > 1) {
        // Add the line to the previous line
        strcat(previous_line, " ");
      }
      strcat(previous_line, current_line);

      // Check if the current line is a new line
      if (*html == '\n') {
        current_line_num++;
        current_word_num = 1;
        strcpy(current_line, "");
      }

      // Check if the previous line is a new line
      if (current_line_num > 1 && previous_line_num > 1) {
        previous_line_num++;
        previous_word_num = 1;
        strcpy(previous_line, "");
      }
    }

    printf("%s\n", previous_line);

    free(beautified_html);
    free(current_line);
    free(previous_line);
    free(current_word);
    free(previous_word);
  }

  int main() {
    char* html = "<html><head><title>Test</title></head><body><h1>Hello, World!</h1></body></html>";
    beautify_html(html);
    return 0;
  }