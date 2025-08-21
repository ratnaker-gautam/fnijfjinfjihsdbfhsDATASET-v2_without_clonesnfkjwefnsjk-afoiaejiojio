//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: optimized
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LEN 1024
#define INDENT 4

void html_beautify(char* html) {
  char* current = html;
  char* last_tag = NULL;
  char* curr_tag = NULL;
  char* new_html = NULL;
  int level = 0;

  while (*current != 0) {
    if (*current == '<') {
      curr_tag = current + 1;
      while (*curr_tag != '>') {
        if (*curr_tag == '/') {
          last_tag = curr_tag + 1;
          while (*last_tag == ' ') level--;
          if (level == 0) {
            curr_tag = last_tag + 1;
            break;
          }
        } else if (*curr_tag == ' ') level++;
        curr_tag++;
      }
      if (last_tag != NULL) {
        strcpy(last_tag, ">\n");
      }
      curr_tag = last_tag + 1;
    } else if (*current == '>') {
      if (last_tag != NULL) {
        strcpy(last_tag, ">\n");
      }
      curr_tag = current + 1;
    } else if (*current == '/') {
      curr_tag = current + 1;
      while (*curr_tag != '>') {
        if (*curr_tag == ' ') level--;
        curr_tag++;
      }
      if (level == 0) {
        curr_tag = last_tag + 1;
        break;
      }
    } else {
      continue;
    }
  }

  new_html = (char*)calloc(strlen(html) + 1, sizeof(char));
  if (new_html == NULL) {
    printf("Memory error\n");
    return;
  }

  int i = 0;
  while (current[i] != 0) {
    if (current[i] == '<') {
      if (curr_tag == NULL) {
        new_html[i] = '<';
      } else {
        new_html[i] = '>';
        i++;
        while (current[i] != '>') {
          if (current[i] == ' ') level++;
          i++;
        }
        new_html[i] = '>';
        i++;
      }
    } else if (current[i] == '>') {
      if (curr_tag != NULL) {
        new_html[i] = '>';
      }
    } else {
      new_html[i] = current[i];
    }
    i++;
  }

  printf("%s\n", new_html);

  free(new_html);
}

int main() {
  char html[] = "<html><body><p>This is a paragraph of text.</p><p>This is another paragraph of text.</p></body></html>";
  html_beautify(html);
  return 0;
}