//GEMINI-pro DATASET v1.0 Category: File handling ; Style: artistic
#include <stdio.h>
#include <stdlib.h>

// Define the canvas
char canvas[100][100];

// Define the brush
char brush = '*';

// Define the colors
char colors[] = {'r', 'g', 'b', 'y', 'm', 'c', 'w', 'k'};

// Draw a line on the canvas
void drawLine(int x1, int y1, int x2, int y2) {
  int dx = x2 - x1;
  int dy = y2 - y1;
  int steps = abs(dx) > abs(dy) ? abs(dx) : abs(dy);
  float xIncrement = dx / (float)steps;
  float yIncrement = dy / (float)steps;
  float x = x1;
  float y = y1;
  for (int i = 0; i <= steps; i++) {
    canvas[(int)y][(int)x] = brush;
    x += xIncrement;
    y += yIncrement;
  }
}

// Draw a circle on the canvas
void drawCircle(int x, int y, int radius) {
  for (int i = -radius; i <= radius; i++) {
    for (int j = -radius; j <= radius; j++) {
      if (i * i + j * j <= radius * radius) {
        canvas[y + i][x + j] = brush;
      }
    }
  }
}

// Print the canvas to the console
void printCanvas() {
  for (int i = 0; i < 100; i++) {
    for (int j = 0; j < 100; j++) {
      printf("%c", canvas[i][j]);
    }
    printf("\n");
  }
}

// Get a random color
char getRandomColor() {
  return colors[rand() % 8];
}

// Main function
int main() {
  // Initialize the canvas to white
  for (int i = 0; i < 100; i++) {
    for (int j = 0; j < 100; j++) {
      canvas[i][j] = ' ';
    }
  }

  // Draw some random lines and circles
  for (int i = 0; i < 100; i++) {
    brush = getRandomColor();
    int x1 = rand() % 100;
    int y1 = rand() % 100;
    int x2 = rand() % 100;
    int y2 = rand() % 100;
    drawLine(x1, y1, x2, y2);
    int x = rand() % 100;
    int y = rand() % 100;
    int radius = rand() % 50;
    drawCircle(x, y, radius);
  }

  // Print the canvas to the console
  printCanvas();

  return 0;
}