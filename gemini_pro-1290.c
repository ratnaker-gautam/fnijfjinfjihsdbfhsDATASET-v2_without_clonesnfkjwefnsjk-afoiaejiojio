//GEMINI-pro DATASET v1.0 Category: HTML beautifier ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
  char *html = "<html><head><title>My Page</title></head><body><h1>Hello World!</h1></body></html>";
  char *beautified = malloc(strlen(html) * 2);
  int i, j, k;
  int in_tag = 0;
  int in_comment = 0;
  int in_string = 0;
  char *tag_name = NULL;
  char *attr_name = NULL;
  char *attr_value = NULL;

  for (i = 0, j = 0; html[i] != '\0'; i++) {
    if (!in_comment && !in_string && html[i] == '<') {
      in_tag = 1;
      tag_name = malloc(32);
      j = 0;
    } else if (in_tag && !in_comment && !in_string && html[i] == '>') {
      in_tag = 0;
      tag_name[j] = '\0';
      if (strcmp(tag_name, "!--") == 0) {
        in_comment = 1;
      } else if (strcmp(tag_name, "style") == 0 || strcmp(tag_name, "script") == 0) {
        in_string = 1;
      } else if (strcmp(tag_name, "br") == 0 || strcmp(tag_name, "hr") == 0 || strcmp(tag_name, "img") == 0) {
        beautified[j++] = '\n';
        beautified[j++] = '<';
        beautified[j++] = '/';
        beautified[j++] = tag_name[0];
        beautified[j++] = '>';
        beautified[j++] = '\n';
      } else {
        beautified[j++] = '\n';
        beautified[j++] = '<';
        beautified[j++] = tag_name[0];
        for (k = 1; tag_name[k] != '\0'; k++) {
          beautified[j++] = tag_name[k];
        }
        beautified[j++] = '>';
        beautified[j++] = '\n';
      }
      free(tag_name);
      tag_name = NULL;
    } else if (in_tag && !in_comment && !in_string && html[i] == ' ') {
      tag_name[j] = '\0';
      attr_name = malloc(32);
      j = 0;
    } else if (in_tag && !in_comment && !in_string && html[i] == '=') {
      attr_name[j] = '\0';
      attr_value = malloc(32);
      j = 0;
    } else if (in_tag && !in_comment && !in_string && html[i] == '"') {
      if (attr_value != NULL) {
        attr_value[j] = '\0';
        beautified[j++] = ' ';
        beautified[j++] = attr_name[0];
        for (k = 1; attr_name[k] != '\0'; k++) {
          beautified[j++] = attr_name[k];
        }
        beautified[j++] = '=';
        beautified[j++] = '"';
        beautified[j++] = attr_value[0];
        for (k = 1; attr_value[k] != '\0'; k++) {
          beautified[j++] = attr_value[k];
        }
        beautified[j++] = '"';
        free(attr_name);
        free(attr_value);
        attr_name = NULL;
        attr_value = NULL;
      }
    } else if (in_tag && !in_comment && !in_string && html[i] == '>') {
      tag_name[j] = '\0';
      beautified[j++] = '\n';
      beautified[j++] = '<';
      beautified[j++] = '/';
      beautified[j++] = tag_name[0];
      for (k = 1; tag_name[k] != '\0'; k++) {
        beautified[j++] = tag_name[k];
      }
      beautified[j++] = '>';
      beautified[j++] = '\n';
      free(tag_name);
      tag_name = NULL;
      in_tag = 0;
    } else if (in_comment && !in_string && html[i] == '-' && html[i + 1] == '-') {
      in_comment = 0;
    } else if (in_string && !in_comment && html[i] == '"') {
      in_string = 0;
    } else {
      if (in_tag && !in_comment && !in_string) {
        tag_name[j++] = html[i];
      } else if (in_tag && !in_comment && !in_string) {
        attr_name[j++] = html[i];
      } else if (in_tag && !in_comment && !in_string) {
        attr_value[j++] = html[i];
      } else {
        beautified[j++] = html[i];
      }
    }
  }
  beautified[j] = '\0';

  printf("%s", beautified);

  free(beautified);

  return 0;
}