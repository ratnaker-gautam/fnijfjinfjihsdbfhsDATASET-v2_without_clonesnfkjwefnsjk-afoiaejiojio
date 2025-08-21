//GEMINI-pro DATASET v1.0 Category: Cat Language Translator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

int main(int argc, char** argv) {
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <input file>\n", argv[0]);
    return EXIT_FAILURE;
  }

  FILE* inputFile = fopen(argv[1], "r");
  if (inputFile == NULL) {
    fprintf(stderr, "Error opening input file: %s\n", argv[1]);
    return EXIT_FAILURE;
  }

  char line[MAX_LINE_LENGTH];
  while (fgets(line, MAX_LINE_LENGTH, inputFile) != NULL) {
    // Remove any trailing newline characters.
    int lineLength = strlen(line);
    if (lineLength > 0 && line[lineLength - 1] == '\n') {
      line[lineLength - 1] = '\0';
      lineLength--;
    }

    // Translate the line into Cat Language.
    char* translatedLine = malloc(lineLength * sizeof(char) + 1);
    if (translatedLine == NULL) {
      fprintf(stderr, "Error allocating memory for translated line\n");
      fclose(inputFile);
      return EXIT_FAILURE;
    }

    int i;
    for (i = 0; i < lineLength; i++) {
      char c = line[i];
      switch (c) {
        case 'a':
          translatedLine[i] = 'm';
          break;
        case 'e':
          translatedLine[i] = 'o';
          break;
        case 'i':
          translatedLine[i] = 'u';
          break;
        case 'o':
          translatedLine[i] = 'a';
          break;
        case 'u':
          translatedLine[i] = 'e';
          break;
        default:
          translatedLine[i] = c;
          break;
      }
    }
    translatedLine[lineLength] = '\0';

    // Print the translated line.
    printf("%s\n", translatedLine);

    // Free the memory allocated for the translated line.
    free(translatedLine);
  }

  // Close the input file.
  fclose(inputFile);

  return EXIT_SUCCESS;
}