//GEMINI-pro DATASET v1.0 Category: Color Code Converter ; Style: shocked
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

int main() {
  char input[256];
  int r, g, b;
  char *endptr;

  printf("Enter a color code in RGB format (e.g., \"255 255 255\" for white): ");
  fgets(input, sizeof(input), stdin);

  r = strtol(input, &endptr, 10);
  if (endptr == input || *endptr != ' ') {
    printf("Invalid input! Please enter a valid RGB color code.\n");
    return EXIT_FAILURE;
  }

  g = strtol(endptr + 1, &endptr, 10);
  if (endptr == input || *endptr != ' ') {
    printf("Invalid input! Please enter a valid RGB color code.\n");
    return EXIT_FAILURE;
  }

  b = strtol(endptr + 1, &endptr, 10);
  if (endptr == input || *endptr != '\n') {
    printf("Invalid input! Please enter a valid RGB color code.\n");
    return EXIT_FAILURE;
  }

  if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255) {
    printf("Invalid input! RGB values must be between 0 and 255.\n");
    return EXIT_FAILURE;
  }

  printf("The color code \"%s\" is a %s shade of %s.\n", input,
         r == g && g == b ? "monochromatic" : "polychromatic",
         r > g && r > b ? "red" : (g > b ? "green" : "blue"));

  printf("\nHere is a preview of the color:\n");
  printf("  Foreground: %s%s█%s\n", YELLOW, BLACK, RESET);
  printf("  Background: %s%s█%s\n", BLACK, r == g && g == b ? WHITE : YELLOW, RESET);

  return EXIT_SUCCESS;
}