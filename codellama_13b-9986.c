//Code Llama-13B DATASET v1.0 Category: HTML beautifier ; Style: dynamic
// A dynamic style C HTML beautifier example program
#include <stdio.h>
#include <string.h>

void html_beautifier(char *html_code) {
  char *new_html_code = malloc(strlen(html_code) * sizeof(char));
  char *tag_name = malloc(32 * sizeof(char));
  int tag_count = 0;
  int tag_length = 0;
  int index = 0;
  int i = 0;
  while (html_code[index] != '\0') {
    if (html_code[index] == '<') {
      tag_count++;
      i = 0;
      while (html_code[index] != '>' && html_code[index] != '\0') {
        tag_name[i] = html_code[index];
        i++;
        index++;
      }
      tag_name[i] = '\0';
      tag_length = strlen(tag_name);
      if (tag_length > 0) {
        if (tag_name[0] != '/') {
          new_html_code[i] = ' ';
          i++;
          for (int j = 0; j < tag_length; j++) {
            new_html_code[i] = tolower(tag_name[j]);
            i++;
          }
        }
      }
    } else if (html_code[index] == '>') {
      new_html_code[i] = ' ';
      i++;
      new_html_code[i] = ' ';
      i++;
    } else {
      new_html_code[i] = html_code[index];
      i++;
    }
    index++;
  }
  new_html_code[i] = '\0';
  printf("%s", new_html_code);
  free(new_html_code);
  free(tag_name);
}

int main() {
  char *html_code = "<html><head><title>Test</title></head><body><h1>Hello World!</h1></body></html>";
  html_beautifier(html_code);
  return 0;
}