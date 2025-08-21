//GEMINI-pro DATASET v1.0 Category: HTML beautifier ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NESTING_LEVEL 10

typedef struct {
  char *content;
  int length;
  int nesting_level;
} html_node;

html_node *create_html_node(char *content, int length, int nesting_level) {
  html_node *node = malloc(sizeof(html_node));
  if (node == NULL) {
    return NULL;
  }

  node->content = malloc(length + 1);
  if (node->content == NULL) {
    free(node);
    return NULL;
  }

  memcpy(node->content, content, length);
  node->content[length] = '\0';
  node->length = length;
  node->nesting_level = nesting_level;

  return node;
}

void free_html_node(html_node *node) {
  free(node->content);
  free(node);
}

html_node *parse_html(char *html) {
  html_node *root_node = create_html_node("", 0, 0);
  if (root_node == NULL) {
    return NULL;
  }

  int nesting_level = 0;
  int start_index = 0;
  int end_index = 0;

  while (end_index < strlen(html)) {
    if (html[end_index] == '<') {
      if (end_index > start_index) {
        html_node *text_node = create_html_node(html + start_index, end_index - start_index, nesting_level);
        if (text_node == NULL) {
          free_html_node(root_node);
          return NULL;
        }

        add_html_node_to_tree(root_node, text_node);
      }

      start_index = end_index + 1;
      nesting_level++;
    } else if (html[end_index] == '>') {
      if (end_index > start_index) {
        html_node *tag_node = create_html_node(html + start_index, end_index - start_index, nesting_level);
        if (tag_node == NULL) {
          free_html_node(root_node);
          return NULL;
        }

        add_html_node_to_tree(root_node, tag_node);
      }

      start_index = end_index + 1;
      nesting_level--;
    }

    end_index++;
  }

  if (end_index > start_index) {
    html_node *text_node = create_html_node(html + start_index, end_index - start_index, nesting_level);
    if (text_node == NULL) {
      free_html_node(root_node);
      return NULL;
    }

    add_html_node_to_tree(root_node, text_node);
  }

  return root_node;
}

void add_html_node_to_tree(html_node *parent_node, html_node *child_node) {
  if (parent_node->nesting_level >= MAX_NESTING_LEVEL) {
    free_html_node(child_node);
    return;
  }

  if (parent_node->length == 0) {
    parent_node->content = child_node->content;
    parent_node->length = child_node->length;
    parent_node->nesting_level = child_node->nesting_level;
    free(child_node);
  } else {
    parent_node->content = realloc(parent_node->content, parent_node->length + child_node->length + 1);
    if (parent_node->content == NULL) {
      free_html_node(child_node);
      return;
    }

    memcpy(parent_node->content + parent_node->length, child_node->content, child_node->length);
    parent_node->content[parent_node->length + child_node->length] = '\0';
    parent_node->length += child_node->length;
    parent_node->nesting_level = child_node->nesting_level;
    free(child_node);
  }
}

void beautify_html(html_node *node) {
  if (node->nesting_level == 0) {
    return;
  }

  char *new_content = malloc(node->length + 2 * node->nesting_level + 1);
  if (new_content == NULL) {
    return;
  }

  int new_index = 0;
  for (int i = 0; i < node->length; i++) {
    if (node->content[i] == '<') {
      new_content[new_index++] = node->content[i];
      new_content[new_index++] = '\n';
      for (int j = 0; j < node->nesting_level; j++) {
        new_content[new_index++] = ' ';
      }
    } else if (node->content[i] == '>') {
      new_content[new_index++] = node->content[i];
      new_content[new_index++] = '\n';
    } else {
      new_content[new_index++] = node->content[i];
    }
  }

  free(node->content);
  node->content = new_content;
  node->length = new_index;
}

void print_html(html_node *node) {
  printf("%s", node->content);
}

int main() {
  char *html = "<html><head><title>Hello World</title></head><body><h1>Hello World</h1></body></html>";

  html_node *root_node = parse_html(html);
  if (root_node == NULL) {
    return 1;
  }

  beautify_html(root_node);
  print_html(root_node);

  free_html_node(root_node);

  return 0;
}