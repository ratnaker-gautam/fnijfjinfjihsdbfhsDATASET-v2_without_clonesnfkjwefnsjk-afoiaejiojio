//GEMINI-pro DATASET v1.0 Category: Color Code Converter ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Color code constants
#define BLACK "\033[0;30m"
#define RED "\033[0;31m"
#define GREEN "\033[0;32m"
#define YELLOW "\033[0;33m"
#define BLUE "\033[0;34m"
#define MAGENTA "\033[0;35m"
#define CYAN "\033[0;36m"
#define WHITE "\033[0;37m"
#define RESET "\033[0m"

// Function to convert a color name to its corresponding color code
char *getColorCode(char *colorName) {
  if (strcmp(colorName, "black") == 0) {
    return BLACK;
  } else if (strcmp(colorName, "red") == 0) {
    return RED;
  } else if (strcmp(colorName, "green") == 0) {
    return GREEN;
  } else if (strcmp(colorName, "yellow") == 0) {
    return YELLOW;
  } else if (strcmp(colorName, "blue") == 0) {
    return BLUE;
  } else if (strcmp(colorName, "magenta") == 0) {
    return MAGENTA;
  } else if (strcmp(colorName, "cyan") == 0) {
    return CYAN;
  } else if (strcmp(colorName, "white") == 0) {
    return WHITE;
  } else {
    return RESET;
  }
}

// Function to print a message in the specified color
void printInColor(char *colorName, char *message) {
  char *colorCode = getColorCode(colorName);
  printf("%s%s%s\n", colorCode, message, RESET);
}

int main() {
  // Print a rainbow of messages
  printInColor("red", "Red");
  printInColor("orange", "Orange");
  printInColor("yellow", "Yellow");
  printInColor("green", "Green");
  printInColor("blue", "Blue");
  printInColor("indigo", "Indigo");
  printInColor("violet", "Violet");

  // Print a message in a random color
  char *colors[] = {BLACK, RED, GREEN, YELLOW, BLUE, MAGENTA, CYAN, WHITE};
  int randomColorIndex = rand() % 8;
  printInColor(colors[randomColorIndex], "This message is in a random color!");

  return 0;
}