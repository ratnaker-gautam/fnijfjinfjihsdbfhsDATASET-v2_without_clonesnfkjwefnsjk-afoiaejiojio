//GEMINI-pro DATASET v1.0 Category: Text processing ; Style: post-apocalyptic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

#define BUFSIZE 1024

int main(int argc, char **argv) {
  char buf[BUFSIZE];
  char *input, *output;
  int len, i, j, k;

  if (argc != 3) {
    fprintf(stderr, "Usage: %s inputfile outputfile\n", argv[0]);
    return 1;
  }

  // Read the input file
  input = malloc(BUFSIZE);
  if (!input) {
    perror("malloc");
    return 1;
  }
  len = read(fileno(stdin), input, BUFSIZE);
  if (len < 0) {
    perror("read");
    return 1;
  }

  // Convert the input to uppercase
  for (i = 0; i < len; i++) {
    input[i] = toupper(input[i]);
  }

  // Remove all spaces and punctuation from the input
  output = malloc(BUFSIZE);
  if (!output) {
    perror("malloc");
    return 1;
  }
  j = 0;
  for (i = 0; i < len; i++) {
    if (input[i] >= 'A' && input[i] <= 'Z') {
      output[j++] = input[i];
    }
  }
  output[j] = '\0';

  // Reverse the order of the characters in the output
  for (i = 0, j = strlen(output) - 1; i < j; i++, j--) {
    k = output[i];
    output[i] = output[j];
    output[j] = k;
  }

  // Write the output to the output file
  if (write(fileno(stdout), output, strlen(output)) < 0) {
    perror("write");
    return 1;
  }

  return 0;
}