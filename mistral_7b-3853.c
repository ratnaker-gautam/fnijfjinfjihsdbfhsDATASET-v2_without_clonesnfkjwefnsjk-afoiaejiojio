//MISTRAL-7B DATASET v1.0 Category: Geometric algorithms ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

typedef struct {
  double x, y;
} point;

point random_point() {
  point p;
  p.x = (rand() % 100 + 1) / 10.0;
  p.y = (rand() % 100 + 1) / 10.0;
  return p;
}

double distance_to_corner(point p, int corner) {
  double side_length = 10.0;
  point corners[4] = {
    {-side_length / 2.0, side_length / 2.0},
    {side_length / 2.0, side_length / 2.0},
    {-side_length / 2.0, -side_length / 2.0},
    {side_length / 2.0, -side_length / 2.0}
  };

  point diff;
  double dist;

  diff.x = p.x - corners[corner % 4].x;
  diff.y = p.y - corners[corner % 4].y;

  dist = sqrt(pow(diff.x, 2.0) + pow(diff.y, 2.0));

  return dist;
}

void print_point_and_distance(point p, int corner) {
  double dist = distance_to_corner(p, corner);

  printf("\nPoint: (%lf, %lf)\n", p.x, p.y);
  printf("Distance to corner %d: %lf\n", corner + 1, dist);

  if (dist < 1.5) {
    printf("You're so close! Just a little more and you'll be hugging that corner!\n");
  } else if (dist < 3.0) {
    printf("You're getting warmer! Keep it up!\n");
  } else {
    printf("You're far away! Better luck next time!\n");
  }
}

int main() {
  srand(time(NULL));
  int corners = 4;
  int num_points = 10;

  int corner;
  point p;

  printf("Welcome to the Curious Square Game!\n");
  printf("Your goal is to generate random points within this square and find the nearest corner to each point.\n");

  for (int i = 0; i < num_points; i++) {
    p = random_point();
    corner = (rand() % corners) + 1;
    print_point_and_distance(p, corner);
  }

  return 0;
}