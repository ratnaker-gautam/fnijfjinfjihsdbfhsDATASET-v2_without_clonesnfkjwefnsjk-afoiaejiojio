//GEMINI-pro DATASET v1.0 Category: Pattern printing ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>

int main()
{
  // Set up the canvas
  int width = 80;
  int height = 25;
  char canvas[width][height];
  for (int i = 0; i < width; i++) {
    for (int j = 0; j < height; j++) {
      canvas[i][j] = ' ';
    }
  }

  // Draw a happy face
  int x = width / 2;
  int y = height / 2;
  int radius = 10;
  for (int i = x - radius; i <= x + radius; i++) {
    for (int j = y - radius; j <= y + radius; j++) {
      if ((i - x) * (i - x) + (j - y) * (j - y) <= radius * radius) {
        canvas[i][j] = '*';
      }
    }
  }

  // Draw the eyes
  int eye_radius = 2;
  for (int i = x - eye_radius; i <= x + eye_radius; i++) {
    for (int j = y - eye_radius - 5; j <= y + eye_radius - 5; j++) {
      if ((i - x) * (i - x) + (j - y) * (j - y) <= eye_radius * eye_radius) {
        canvas[i][j] = 'o';
      }
    }
  }

  // Draw the mouth
  int mouth_width = 10;
  int mouth_height = 5;
  for (int i = x - mouth_width / 2; i <= x + mouth_width / 2; i++) {
    for (int j = y + mouth_height; j <= y + mouth_height + 2; j++) {
      canvas[i][j] = '-';
    }
  }

  // Print the canvas
  for (int i = 0; i < height; i++) {
    for (int j = 0; j < width; j++) {
      printf("%c", canvas[j][i]);
    }
    printf("\n");
  }

  return 0;
}