//GEMINI-pro DATASET v1.0 Category: Word Count Tool ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
 * A C Word Count Tool.
 *
 * This program reads a text file and counts the number of words in it.
 * It then prints the word count to the console.
 *
 * The program is written in a Donald Knuth style.
 */

/*
 * The main function of the program.
 *
 * @param argc The number of command-line arguments.
 * @param argv The array of command-line arguments.
 * @return The exit code of the program.
 */
int main(int argc, char *argv[]) {
  /*
   * Check if the user specified a file name.
   */
  if (argc < 2) {
    fprintf(stderr, "Usage: %s <file name>\n", argv[0]);
    return EXIT_FAILURE;
  }

  /*
   * Open the file.
   */
  FILE *file = fopen(argv[1], "r");
  if (file == NULL) {
    fprintf(stderr, "Error opening file: %s\n", argv[1]);
    return EXIT_FAILURE;
  }

  /*
   * Initialize the word count.
   */
  int word_count = 0;

  /*
   * Read the file line by line.
   */
  char line[1024];
  while (fgets(line, sizeof(line), file) != NULL) {
    /*
     * Tokenize the line into words.
     */
    char *tokens = strtok(line, " ");
    while (tokens != NULL) {
      /*
       * Increment the word count.
       */
      word_count++;

      /*
       * Get the next token.
       */
      tokens = strtok(NULL, " ");
    }
  }

  /*
   * Close the file.
   */
  fclose(file);

  /*
   * Print the word count to the console.
   */
  printf("Word count: %d\n", word_count);

  return EXIT_SUCCESS;
}