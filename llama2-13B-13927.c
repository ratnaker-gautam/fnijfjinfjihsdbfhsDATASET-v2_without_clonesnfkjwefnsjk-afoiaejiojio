//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: curious
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LEN 1024

void html_beautify(char *input) {
  char *output = "";
  char *cur = input;
  char *last_tag_start = NULL;
  char *last_tag_end = NULL;
  char *current_tag = NULL;
  char *current_attr = NULL;

  while (*cur) {
    if (*cur == '<') {
      last_tag_start = cur;
      current_tag = cur;
      while (*cur && *cur != '>') {
        cur++;
      }
      last_tag_end = cur;
      current_attr = NULL;

      if (strcmp(current_tag, "br") == 0) {
        printf("&br&\n");
      } else if (strcmp(current_tag, "img") == 0) {
        printf("&img ");
        if (current_attr) {
          printf("%s", current_attr);
        }
        printf(">\n");
      } else if (strcmp(current_tag, "a") == 0) {
        printf("&a ");
        if (current_attr) {
          printf("%s", current_attr);
        }
        printf("href=\"%s\"\n", last_tag_start + 1);
      } else if (strcmp(current_tag, "b") == 0) {
        printf("&b ");
        if (current_attr) {
          printf("%s", current_attr);
        }
        printf(">\n");
      } else if (strcmp(current_tag, "i") == 0) {
        printf("&i ");
        if (current_attr) {
          printf("%s", current_attr);
        }
        printf(">\n");
      } else if (strcmp(current_tag, "u") == 0) {
        printf("&u ");
        if (current_attr) {
          printf("%s", current_attr);
        }
        printf(">\n");
      } else if (strcmp(current_tag, "strike") == 0) {
        printf("&strike ");
        if (current_attr) {
          printf("%s", current_attr);
        }
        printf(">\n");
      } else {
        printf("&%s ", current_tag);
        if (current_attr) {
          printf("%s", current_attr);
        }
        printf("\n");
      }
      last_tag_start = NULL;
      last_tag_end = NULL;
      current_tag = NULL;
      current_attr = NULL;
    } else {
      output = output + *cur;
    }
  }
  printf("%s", output);
}

int main() {
  char input[] = "<b>Hello <a href=\"https://www.example.com\">world</a>!</b>";
  html_beautify(input);
  return 0;
}