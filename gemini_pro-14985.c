//GEMINI-pro DATASET v1.0 Category: HTML beautifier ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

char *html_beautify(char *html) {
  int i, j, k, l, m, n;
  int len = strlen(html);
  char *result = malloc(len * 2);
  char *temp = malloc(len * 2);
  char *tags = malloc(len);
  char *attrs = malloc(len);
  char *values = malloc(len);
  int tag_count = 0;
  int attr_count = 0;
  int value_count = 0;

  // Parse the HTML
  for (i = 0, j = 0; i < len; i++) {
    if (html[i] == '<') {
      for (j = i + 1; j < len; j++) {
        if (html[j] == '>') {
          break;
        }
      }
      tags[tag_count++] = strndup(html + i + 1, j - i - 1);
      i = j;
    } else if (html[i] == ' ') {
      for (j = i + 1; j < len; j++) {
        if (html[j] == '=' || html[j] == '>') {
          break;
        }
      }
      attrs[attr_count++] = strndup(html + i + 1, j - i - 1);
      i = j;
    } else if (html[i] == '=') {
      for (j = i + 1; j < len; j++) {
        if (html[j] == '"' || html[j] == '>') {
          break;
        }
      }
      values[value_count++] = strndup(html + i + 1, j - i - 1);
      i = j;
    }
  }

  // Beautify the HTML
  for (i = 0, j = 0, k = 0, l = 0, m = 0, n = 0; i < len; i++) {
    if (html[i] == '<') {
      result[j++] = '<';
      for (k = 0; k < tag_count; k++) {
        if (strcmp(tags[k], "br") == 0 || strcmp(tags[k], "hr") == 0) {
          result[j++] = '\n';
        } else {
          result[j++] = ' ';
        }
        result[j++] = tags[k];
      }
      for (k = 0; k < attr_count; k++) {
        result[j++] = ' ';
        result[j++] = attrs[k];
        result[j++] = '=';
        result[j++] = '"';
        result[j++] = values[k];
        result[j++] = '"';
      }
      result[j++] = '>';
      for (k = 0; k < tag_count; k++) {
        result[j++] = '\n';
      }
    } else if (html[i] == ' ') {
      result[j++] = ' ';
    } else {
      result[j++] = html[i];
    }
  }

  // Free the allocated memory
  free(html);
  free(temp);
  free(tags);
  free(attrs);
  free(values);

  return result;
}

int main() {
  char *html = "<html><head><title>Example</title></head><body><h1>Hello, world!</h1></body></html>";
  char *result = html_beautify(html);
  printf("%s", result);
  free(result);
  return 0;
}