//GEMINI-pro DATASET v1.0 Category: Ebook reader ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 1000
#define MAX_LINE_LENGTH 1024

char *lines[MAX_LINES];
int num_lines = 0;

void read_file(char *filename) {
  FILE *file = fopen(filename, "r");
  if (file == NULL) {
    perror("Error opening file");
    exit(1);
  }

  char line[MAX_LINE_LENGTH];
  while (fgets(line, sizeof(line), file) != NULL) {
    lines[num_lines] = strdup(line);
    num_lines++;
  }

  fclose(file);
}

void print_lines(int start, int end) {
  for (int i = start; i <= end; i++) {
    printf("%s", lines[i]);
  }
}

int main(int argc, char *argv[]) {
  if (argc != 2) {
    printf("Usage: %s filename\n", argv[0]);
    exit(1);
  }

  read_file(argv[1]);

  int start = 0;
  int end = num_lines - 1;

  while (1) {
    printf("[%d-%d] ", start, end);
    print_lines(start, end);

    char input[10];
    printf("\n(n)ext, (p)revious, (q)uit: ");
    scanf("%s", input);

    if (strcmp(input, "n") == 0) {
      start += 10;
      end += 10;
      if (start >= num_lines) {
        start = num_lines - 1;
        end = num_lines - 1;
      }
    } else if (strcmp(input, "p") == 0) {
      start -= 10;
      end -= 10;
      if (start < 0) {
        start = 0;
        end = 0;
      }
    } else if (strcmp(input, "q") == 0) {
      break;
    }
  }

  return 0;
}