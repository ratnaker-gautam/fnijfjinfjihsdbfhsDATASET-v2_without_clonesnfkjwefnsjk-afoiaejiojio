//GEMINI-pro DATASET v1.0 Category: Text Summarizer ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to summarize a text
char *summarize(char *text, int length) {
  // Allocate memory for the summary
  char *summary = malloc(length / 4 + 1);
  if (summary == NULL) {
    return NULL;
  }

  // Tokenize the text
  char *tokens[100];
  int num_tokens = 0;
  char *token = strtok(text, " ");
  while (token != NULL) {
    tokens[num_tokens] = token;
    num_tokens++;
    token = strtok(NULL, " ");
  }

  // Find the most frequent tokens
  int frequencies[100];
  for (int i = 0; i < num_tokens; i++) {
    frequencies[i] = 0;
  }
  for (int i = 0; i < num_tokens; i++) {
    for (int j = 0; j < num_tokens; j++) {
      if (strcmp(tokens[i], tokens[j]) == 0) {
        frequencies[i]++;
      }
    }
  }

  // Sort the tokens by frequency
  for (int i = 0; i < num_tokens - 1; i++) {
    for (int j = 0; j < num_tokens - i - 1; j++) {
      if (frequencies[j] < frequencies[j + 1]) {
        int temp = frequencies[j];
        frequencies[j] = frequencies[j + 1];
        frequencies[j + 1] = temp;

        char *temp_token = tokens[j];
        tokens[j] = tokens[j + 1];
        tokens[j + 1] = temp_token;
      }
    }
  }

  // Create the summary
  int summary_length = 0;
  for (int i = 0; i < num_tokens; i++) {
    if (summary_length + strlen(tokens[i]) + 1 <= length / 4) {
      summary_length += strlen(tokens[i]) + 1;
      strcat(summary, tokens[i]);
      strcat(summary, " ");
    } else {
      break;
    }
  }

  // Return the summary
  return summary;
}

int main() {
  // Get the text from the user
  char text[1000];
  printf("Enter the text to summarize: ");
  fgets(text, 1000, stdin);

  // Summarize the text
  char *summary = summarize(text, strlen(text));
  if (summary == NULL) {
    printf("Error: Could not summarize the text.\n");
  } else {
    printf("Summary: %s", summary);
  }

  // Free the memory allocated for the summary
  free(summary);

  return 0;
}