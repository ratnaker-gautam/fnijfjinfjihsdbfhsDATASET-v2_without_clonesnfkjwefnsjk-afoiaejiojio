//GEMINI-pro DATASET v1.0 Category: Text to ASCII art generator ; Style: authentic
#include <stdio.h>
#include <stdlib.h>

#define MAX_WIDTH 80
#define MAX_HEIGHT 25

char *text_to_ascii_art(const char *text, int width, int height) {
  if (width < 1 || height < 1) {
    return NULL;
  }

  int text_length = strlen(text);
  if (text_length > width * height) {
    return NULL;
  }

  char *ascii_art = malloc(width * height + 1);
  if (ascii_art == NULL) {
    return NULL;
  }

  int x = 0;
  int y = 0;
  for (int i = 0; i < text_length; i++) {
    ascii_art[y * width + x] = text[i];
    x++;
    if (x >= width) {
      x = 0;
      y++;
    }
  }

  for (int i = y; i < height; i++) {
    for (int j = 0; j < width; j++) {
      ascii_art[i * width + j] = ' ';
    }
  }

  ascii_art[width * height] = '\0';

  return ascii_art;
}

int main() {
  const char *text = "Hello, world!";
  int width = 20;
  int height = 10;

  char *ascii_art = text_to_ascii_art(text, width, height);
  if (ascii_art == NULL) {
    printf("Error: Could not generate ASCII art.\n");
    return EXIT_FAILURE;
  }

  printf("%s\n", ascii_art);

  free(ascii_art);

  return EXIT_SUCCESS;
}