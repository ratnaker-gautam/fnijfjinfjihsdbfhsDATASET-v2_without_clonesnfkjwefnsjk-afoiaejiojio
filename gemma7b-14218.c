//Gemma-7B DATASET v1.0 Category: HTML beautifier ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void beautify_html(char *html_code) {
  char *p = html_code;
  char *start = NULL;
  char *end = NULL;

  // Find the first tag
  while (*p && !start) {
    if (*p == '<') {
      start = p;
      end = NULL;
    }
    p++;
  }

  // If there are no tags, return
  if (!start) {
    return;
  }

  // Iterate over the tags and indent the content
  while (start && end) {
    int level = 0;
    char *tag = start;
    char *close_tag = NULL;

    // Count the number of nested tags
    while (tag && strncmp(tag, ")", tag) != 0) {
      level++;
      tag = strchr(tag, '<');
    }

    // Indent the content after the tag
    end = strchr(start, '>');
    int indent = level * 2;
    char *p_indent = malloc(indent);
    memset(p_indent, ' ', indent);
    printf("%s", p_indent);
    printf("%s", end);
    printf("\n");

    start = NULL;
    end = NULL;
  }
}

int main() {
  char html_code[] = "<p>This is a <b>bold</b> sentence. <br>It has some <i>italic</i> text. <blockquote><p>This is a quote.</p></blockquote></p>";

  beautify_html(html_code);

  return 0;
}