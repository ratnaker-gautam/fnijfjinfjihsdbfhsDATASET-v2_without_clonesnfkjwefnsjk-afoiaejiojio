//GEMINI-pro DATASET v1.0 Category: HTML beautifier ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to remove leading and trailing whitespace from a string
char *trim(char *str) {
  char *end;

  // Trim leading whitespace
  while(isspace(*str)) str++;

  // Trim trailing whitespace
  end = str + strlen(str) - 1;
  while(end > str && isspace(*end)) end--;

  // Write new null terminator
  *(end + 1) = '\0';

  return str;
}

// Function to break a string into tokens
char **tokenize(char *str, char *delims, int *num_tokens) {
  char *token;
  char **tokens;
  int i = 0;

  // Allocate memory for tokens
  tokens = malloc(sizeof(char *) * 10);
  if (!tokens) return NULL;

  // Break string into tokens
  token = strtok(str, delims);
  while (token != NULL) {
    tokens[i] = strdup(token);
    if (!tokens[i]) {
      // Free memory allocated for tokens
      for (int j = 0; j < i; j++) free(tokens[j]);
      free(tokens);
      return NULL;
    }
    i++;

    // Reallocate memory for tokens if necessary
    if (i == 10) {
      tokens = realloc(tokens, sizeof(char *) * (i + 10));
      if (!tokens) {
        // Free memory allocated for tokens
        for (int j = 0; j < i; j++) free(tokens[j]);
        free(tokens);
        return NULL;
      }
    }

    // Get next token
    token = strtok(NULL, delims);
  }

  *num_tokens = i;
  return tokens;
}

// Function to beautify HTML code
char *beautify_html(char *html) {
  char *beautified_html;
  char **tokens;
  int num_tokens;
  int indent_level = 0;
  int i;

  // Tokenize HTML code
  tokens = tokenize(html, "<>", &num_tokens);
  if (!tokens) return NULL;

  // Allocate memory for beautified HTML code
  beautified_html = malloc(sizeof(char) * 1024);
  if (!beautified_html) {
    // Free memory allocated for tokens
    for (int i = 0; i < num_tokens; i++) free(tokens[i]);
    free(tokens);
    return NULL;
  }

  // Beautify HTML code
  for (i = 0; i < num_tokens; i++) {
    // Indent code if necessary
    if (strcmp(tokens[i], "<") == 0) {
      indent_level++;
      strcat(beautified_html, "\n");
      for (int j = 0; j < indent_level; j++) strcat(beautified_html, "  ");
    }

    // Append token to beautified HTML code
    strcat(beautified_html, tokens[i]);

    // Dedent code if necessary
    if (strcmp(tokens[i], ">") == 0) {
      indent_level--;
      strcat(beautified_html, "\n");
      for (int j = 0; j < indent_level; j++) strcat(beautified_html, "  ");
    }
  }

  // Free memory allocated for tokens
  for (int i = 0; i < num_tokens; i++) free(tokens[i]);
  free(tokens);

  return beautified_html;
}

// Main function
int main() {
  char *html = "<html><head><title>Example</title></head><body><h1>Hello, world!</h1></body></html>";
  char *beautified_html;

  // Beautify HTML code
  beautified_html = beautify_html(html);
  if (!beautified_html) {
    fprintf(stderr, "Error: Could not beautify HTML code.\n");
    return EXIT_FAILURE;
  }

  // Print beautified HTML code
  printf("%s", beautified_html);

  // Free memory allocated for beautified HTML code
  free(beautified_html);

  return EXIT_SUCCESS;
}