//GEMINI-pro DATASET v1.0 Category: Color Code Converter ; Style: Cyberpunk
// Cyberpunk Color Code Converter

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define RESET "\033[0m"
#define BLACK "\033[30m"
#define RED "\033[31m"
#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define BLUE "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN "\033[36m"
#define WHITE "\033[37m"
#define BRIGHT "\033[1m"
#define DIM "\033[2m"
#define UNDERLINE "\033[4m"
#define BLINK "\033[5m"
#define REVERSE "\033[7m"
#define HIDDEN "\033[8m"

void convert_color_code(char *s) {
  char *color_code = strtok(s, " ");
  if (color_code == NULL) {
    printf("Invalid color code.\n");
    return;
  }

  char *color_name = strtok(NULL, " ");
  if (color_name == NULL) {
    printf("Invalid color name.\n");
    return;
  }

  printf("%s%s", color_code, color_name);
}

int main() {
  char input[100];

  while (1) {
    printf("Enter a color code and a color name: ");
    fgets(input, sizeof(input), stdin);

    if (strcmp(input, "exit\n") == 0) {
      break;
    }

    convert_color_code(input);
  }

  return 0;
}