//GEMINI-pro DATASET v1.0 Category: HTML beautifier ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NESTING_DEPTH 32

typedef struct {
  char *start;
  char *end;
} Range;

typedef struct {
  Range *ranges;
  int num_ranges;
  int max_depth;
} IndentationState;

void init_indentation_state(IndentationState *state) {
  state->ranges = malloc(sizeof(Range) * MAX_NESTING_DEPTH);
  state->num_ranges = 0;
  state->max_depth = 0;
}

void free_indentation_state(IndentationState *state) {
  free(state->ranges);
}

void push_range(IndentationState *state, Range range) {
  if (state->num_ranges >= MAX_NESTING_DEPTH) {
    fprintf(stderr, "Error: Maximum nesting depth exceeded.\n");
    exit(1);
  }
  state->ranges[state->num_ranges++] = range;
  if (state->num_ranges > state->max_depth) {
    state->max_depth = state->num_ranges;
  }
}

void pop_range(IndentationState *state) {
  if (state->num_ranges == 0) {
    fprintf(stderr, "Error: Range stack is empty.\n");
    exit(1);
  }
  state->num_ranges--;
}

int get_indentation_level(IndentationState *state, int pos) {
  for (int i = state->num_ranges - 1; i >= 0; i--) {
    Range range = state->ranges[i];
    if (pos >= range.start && pos < range.end) {
      return (state->max_depth - i) * 2;
    }
  }
  return 0;
}

char *beautify_html(char *html) {
  IndentationState state;
  init_indentation_state(&state);

  char *result = malloc(strlen(html) * 2);
  int j = 0;

  for (int i = 0; i < strlen(html); i++) {
    char c = html[i];

    switch (c) {
      case '<':
        if (i + 1 < strlen(html) && html[i + 1] == '/') {
          // End tag
          pop_range(&state);
          result[j++] = c;
          i++;
        } else {
          // Start tag
          int start = i;
          while (i < strlen(html) && html[i] != '>') {
            i++;
          }
          int end = i;
          push_range(&state, (Range){.start = start, .end = end});
          result[j++] = c;
          for (int k = start + 1; k < end; k++) {
            result[j++] = html[k];
          }
          result[j++] = '>';
        }
        break;
      case '\n':
        result[j++] = '\n';
        for (int k = 0; k < get_indentation_level(&state, i); k++) {
          result[j++] = ' ';
        }
        break;
      default:
        result[j++] = c;
        break;
    }
  }

  result[j] = '\0';

  free_indentation_state(&state);

  return result;
}

int main() {
  char *html = "<html>\n  <head>\n    <title>Hello, World!</title>\n  </head>\n  <body>\n    <h1>Hello, World!</h1>\n  </body>\n</html>";

  char *beautified_html = beautify_html(html);

  printf("%s", beautified_html);

  free(beautified_html);

  return 0;
}