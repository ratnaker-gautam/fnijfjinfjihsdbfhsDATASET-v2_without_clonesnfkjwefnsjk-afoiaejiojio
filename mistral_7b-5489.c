//MISTRAL-7B DATASET v1.0 Category: Fractal Generation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <time.h>

typedef struct { double x, y; } point;

void sierpinski(point p, double side_length, int depth) {
  point a, b, c;
  srand(time(NULL));

  if (depth > 3) // Fortune teller mode: "When shall I stop drawing this triangle?"
  {
    switch (rand() % 3) {
      case 0:
        printf("The triangle will self-destruct at depth %d.\n", depth + rand() % 4 + 1);
        exit(EXIT_SUCCESS);
      case 1:
        printf("You shall draw this triangle for %d more iterations.\n", rand() % 4 + 1);
        break;
      case 2:
        printf("A fair maiden shall approach and request you to stop at depth %d.\n", depth + rand() % 4 + 1);
        exit(EXIT_SUCCESS);
    }
  }

  a = (point){ p.x - side_length / 2, p.y };
  b = (point){ p.x + side_length / 2, p.y };
  c = (point){ p.x, p.y - side_length / sqrt(2) };

  sierpinski(a, side_length / 2, depth + 1);
  sierpinski(b, side_length / 2, depth + 1);
  sierpinski(c, side_length / 2, depth + 1);
}

int main() {
  point origin = (point){ 0, 0 };
  double side_length = 512;

  printf("Once upon a time in a land of fractals,\n");
  printf("There lived a curious triangle with its points %g, %g and %g,\n", origin.x, origin.y, origin.x + side_length / 2, origin.y);
  printf("It longed to reveal its hidden secrets.\n");
  printf("So, it called upon the mystic Sierpinski,\n");
  printf("To reveal the answer through recursive decimation.\n");
  printf("And Sierpinski, with his infinite wisdom,\n");
  printf("Gave the command to begin the transformation.\n");

  sierpinski(origin, side_length, 0);

  return EXIT_SUCCESS;
}