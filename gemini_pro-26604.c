//GEMINI-pro DATASET v1.0 Category: Performance-Critical Component ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum size of the input string.
#define MAX_INPUT_SIZE 1024

// Define the maximum number of tokens to be parsed.
#define MAX_TOKENS 100

// Define the maximum size of a token.
#define MAX_TOKEN_SIZE 100

// Define the delimiters used to parse the input string.
#define DELIMITERS " \t\n"

// Define the structure of a token.
typedef struct {
  char *value;
  int length;
} Token;

// Function to tokenize the input string.
Token *tokenize(char *input, int *num_tokens) {
  // Allocate memory for the tokens.
  Token *tokens = malloc(sizeof(Token) * MAX_TOKENS);
  if (tokens == NULL) {
    return NULL;
  }

  // Initialize the number of tokens to zero.
  *num_tokens = 0;

  // Parse the input string.
  char *token = strtok(input, DELIMITERS);
  while (token != NULL) {
    // Copy the token to the array of tokens.
    tokens[*num_tokens].value = strdup(token);
    if (tokens[*num_tokens].value == NULL) {
      return NULL;
    }

    // Get the length of the token.
    tokens[*num_tokens].length = strlen(token);

    // Increment the number of tokens.
    (*num_tokens)++;

    // Get the next token.
    token = strtok(NULL, DELIMITERS);
  }

  // Return the array of tokens.
  return tokens;
}

// Function to free the memory allocated for the tokens.
void free_tokens(Token *tokens, int num_tokens) {
  for (int i = 0; i < num_tokens; i++) {
    free(tokens[i].value);
  }
  free(tokens);
}

// Main function.
int main() {
  // Get the input string from the user.
  char input[MAX_INPUT_SIZE];
  printf("Enter the input string: ");
  fgets(input, MAX_INPUT_SIZE, stdin);

  // Tokenize the input string.
  int num_tokens;
  Token *tokens = tokenize(input, &num_tokens);
  if (tokens == NULL) {
    printf("Error tokenizing the input string.\n");
    return EXIT_FAILURE;
  }

  // Print the tokens.
  for (int i = 0; i < num_tokens; i++) {
    printf("Token %d: '%s' (%d characters)\n", i + 1, tokens[i].value, tokens[i].length);
  }

  // Free the memory allocated for the tokens.
  free_tokens(tokens, num_tokens);

  return EXIT_SUCCESS;
}