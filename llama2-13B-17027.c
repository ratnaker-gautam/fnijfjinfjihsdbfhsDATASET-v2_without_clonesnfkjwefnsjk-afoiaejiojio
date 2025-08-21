//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: medieval
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LINE_LENGTH 100
#define MAX_INDENT 4

struct Node {
  char *text;
  int len;
  struct Node *next;
};

struct Node *beautify(char *html) {
  struct Node *root = NULL;
  char *text = html;
  int indent = 0;

  while (*text != '\0') {
    if (*text == '<') {
      text++;
      if (*text == '/') {
        // Close tag
        while (*text != '\0' && *text != '>') {
          text++;
        }
        text++;
      } else {
        // Start tag
        int attrib_count = 0;
        while (*text != '\0' && *text != '>') {
          if (*text == ' ') {
            text++;
            continue;
          }
          if (*text == '\t') {
            text++;
            continue;
          }
          if (*text == '=' && text[1] != '\0') {
            // Attribute
            text++;
            attrib_count++;
          }
        }
        text++;
        struct Node *node = malloc(sizeof(struct Node));
        node->text = text;
        node->len = text - html;
        node->next = root;
        root = node;
      }
    } else {
      // Text
      while (*text != '\0' && *text != ' ' && *text != '\t') {
        text++;
      }
      if (*text == ' ') {
        text++;
      }
    }
  }
  return root;
}

int main() {
  char html[] = "<html><body>Hello, world!</body></html>";
  struct Node *root = beautify(html);
  printf("Beautified HTML:\n");
  print_node(root);
  return 0;
}

void print_node(struct Node *node) {
  if (node == NULL) {
    return;
  }
  printf("[%d] %s\n", node->len, node->text);
  print_node(node->next);
}