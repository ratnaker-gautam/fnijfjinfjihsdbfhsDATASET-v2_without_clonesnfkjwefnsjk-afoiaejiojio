//GEMINI-pro DATASET v1.0 Category: Pattern printing ; Style: lively
// A kaleidoscope of characters dancing on your screen

#include <stdio.h>
#include <stdlib.h>

// Define a canvas of characters
char canvas[20][20];

// Initialize the canvas with spaces
void initCanvas() {
  for (int i = 0; i < 20; i++) {
    for (int j = 0; j < 20; j++) {
      canvas[i][j] = ' ';
    }
  }
}

// Place a character at a specific position on the canvas
void setCharacter(int x, int y, char c) {
  canvas[x][y] = c;
}

// Draw a filled circle on the canvas
void drawFilledCircle(int x, int y, int radius, char c) {
  for (int i = x - radius; i <= x + radius; i++) {
    for (int j = y - radius; j <= y + radius; j++) {
      if ((i - x) * (i - x) + (j - y) * (j - y) <= radius * radius) {
        setCharacter(i, j, c);
      }
    }
  }
}

// Draw a hollow circle on the canvas
void drawHollowCircle(int x, int y, int radius, char c) {
  for (int i = x - radius; i <= x + radius; i++) {
    for (int j = y - radius; j <= y + radius; j++) {
      if ((i - x) * (i - x) + (j - y) * (j - y) == radius * radius) {
        setCharacter(i, j, c);
      }
    }
  }
}

// Draw a line on the canvas
void drawLine(int x1, int y1, int x2, int y2, char c) {
  int dx = x2 - x1;
  int dy = y2 - y1;
  int steps = abs(dx) > abs(dy) ? abs(dx) : abs(dy);
  float xInc = dx / (float)steps;
  float yInc = dy / (float)steps;
  float x = x1;
  float y = y1;
  for (int i = 0; i <= steps; i++) {
    setCharacter(round(x), round(y), c);
    x += xInc;
    y += yInc;
  }
}

// Draw a rectangle on the canvas
void drawRectangle(int x, int y, int width, int height, char c) {
  for (int i = x; i < x + width; i++) {
    setCharacter(i, y, c);
    setCharacter(i, y + height - 1, c);
  }
  for (int i = y + 1; i < y + height - 1; i++) {
    setCharacter(x, i, c);
    setCharacter(x + width - 1, i, c);
  }
}

// Draw a filled rectangle on the canvas
void drawFilledRectangle(int x, int y, int width, int height, char c) {
  for (int i = x; i < x + width; i++) {
    for (int j = y; j < y + height; j++) {
      setCharacter(i, j, c);
    }
  }
}

// Draw a triangle on the canvas
void drawTriangle(int x1, int y1, int x2, int y2, int x3, int y3, char c) {
  drawLine(x1, y1, x2, y2, c);
  drawLine(x2, y2, x3, y3, c);
  drawLine(x3, y3, x1, y1, c);
}

// Draw a filled triangle on the canvas
void drawFilledTriangle(int x1, int y1, int x2, int y2, int x3, int y3, char c) {
  for (int i = 0; i <= y2 - y1; i++) {
    for (int j = 0; j <= x2 - x1; j++) {
      if ((float)(j + i) / (float)(y2 - y1) <= (float)(x2 - x1) / (float)(y3 - y1)) {
        setCharacter(x1 + j, y1 + i, c);
      }
    }
  }
}

// Draw a star on the canvas
void drawStar(int x, int y, int radius, char c) {
  drawLine(x, y - radius, x, y + radius, c);
  drawLine(x - radius, y, x + radius, y, c);
  drawLine(x - radius / 2, y - radius / 2, x + radius / 2, y + radius / 2, c);
  drawLine(x + radius / 2, y - radius / 2, x - radius / 2, y + radius / 2, c);
}

// Draw a filled star on the canvas
void drawFilledStar(int x, int y, int radius, char c) {
  for (int i = 0; i < 2 * radius; i++) {
    for (int j = 0; j < 2 * radius; j++) {
      if ((i - radius) * (i - radius) + (j - radius) * (j - radius) <= radius * radius) {
        setCharacter(x + i, y + j, c);
      }
    }
  }
}

// Animate the canvas
void animate() {
  // Clear the screen
  system("clear");

  // Draw the characters on the screen
  for (int i = 0; i < 20; i++) {
    for (int j = 0; j < 20; j++) {
      printf("%c", canvas[i][j]);
    }
    printf("\n");
  }

  // Sleep for 100 milliseconds
  usleep(100000);
}

// Main function
int main() {
  // Initialize the canvas
  initCanvas();

  // Draw some shapes on the canvas
  drawFilledCircle(10, 10, 5, 'O');
  drawHollowCircle(15, 15, 5, 'O');
  drawLine(0, 0, 19, 19, '-');
  drawRectangle(5, 5, 10, 10, '+');
  drawFilledRectangle(10, 10, 5, 5, '+');
  drawTriangle(0, 19, 10, 0, 19, 19, '*');
  drawFilledTriangle(0, 19, 10, 0, 19, 19, '*');
  drawStar(10, 10, 5, '*');
  drawFilledStar(15, 15, 5, '*');

  // Animate the canvas
  while (1) {
    animate();
  }

  return 0;
}