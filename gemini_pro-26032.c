//GEMINI-pro DATASET v1.0 Category: HTML beautifier ; Style: creative
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#define WHITESPACE " \t\n\r"
#define SIZE 1024

typedef struct node {
  char *content;
  struct node *next;
} node;

typedef struct stack {
  node *top;
} stack;

void push(stack *s, char *content) {
  node *new_node = malloc(sizeof(node));
  new_node->content = strdup(content);
  new_node->next = s->top;
  s->top = new_node;
}

char *pop(stack *s) {
  if (s->top == NULL) {
    return NULL;
  }
  char *content = s->top->content;
  node *next_node = s->top->next;
  free(s->top);
  s->top = next_node;
  return content;
}

char *peek(stack *s) {
  if (s->top == NULL) {
    return NULL;
  }
  return s->top->content;
}

int is_whitespace(char *c) {
  return strchr(WHITESPACE, *c) != NULL;
}

int is_tag(char *c) {
  return *c == '<' || *c == '/';
}

char *trim(char *s) {
  char *start = s;
  while (is_whitespace(start)) {
    start++;
  }
  char *end = s + strlen(s) - 1;
  while (end >= start && is_whitespace(end)) {
    end--;
  }
  return strndup(start, end - start + 1);
}

char *beautify(char *html) {
  stack s;
  s.top = NULL;
  char *result = malloc(SIZE);
  int result_size = 0;
  char *token = strtok(html, WHITESPACE);
  while (token != NULL) {
    if (is_tag(token)) {
      if (*token == '<') {
        push(&s, token);
        strcat(result, token);
        result_size += strlen(token);
      } else {
        char *top = peek(&s);
        if (top != NULL && strcmp(top, token) == 0) {
          pop(&s);
          strcat(result, token);
          result_size += strlen(token);
        } else {
          strcat(result, "\n");
          result_size += 1;
          for (int i = 0; i < s.top->next; i++) {
            strcat(result, "  ");
            result_size += 2;
          }
          push(&s, token);
          strcat(result, token);
          result_size += strlen(token);
        }
      }
    } else {
      strcat(result, token);
      result_size += strlen(token);
    }
    token = strtok(NULL, WHITESPACE);
  }
  return result;
}

int main() {
  char *html = "<html>\n  <head>\n    <title>My Page</title>\n  </head>\n  <body>\n    <h1>Hello World!</h1>\n  </body>\n</html>";
  char *beautified = beautify(html);
  printf("%s\n", beautified);
  free(beautified);
  return 0;
}