//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// A point in 2D space
typedef struct {
  double x;
  double y;
} Point;

// A line segment
typedef struct {
  Point p1;
  Point p2;
} LineSegment;

// A polygon
typedef struct {
  int num_vertices;
  Point *vertices;
} Polygon;

// Function to create a new point
Point *new_point(double x, double y) {
  Point *p = malloc(sizeof(Point));
  p->x = x;
  p->y = y;
  return p;
}

// Function to create a new line segment
LineSegment *new_line_segment(Point *p1, Point *p2) {
  LineSegment *ls = malloc(sizeof(LineSegment));
  ls->p1 = *p1;
  ls->p2 = *p2;
  return ls;
}

// Function to create a new polygon
Polygon *new_polygon(int num_vertices, Point *vertices) {
  Polygon *poly = malloc(sizeof(Polygon));
  poly->num_vertices = num_vertices;
  poly->vertices = vertices;
  return poly;
}

// Function to print a point
void print_point(Point *p) {
  printf("(%f, %f)\n", p->x, p->y);
}

// Function to print a line segment
void print_line_segment(LineSegment *ls) {
  printf("Line segment from ");
  print_point(&ls->p1);
  printf(" to ");
  print_point(&ls->p2);
  printf("\n");
}

// Function to print a polygon
void print_polygon(Polygon *poly) {
  printf("Polygon with %d vertices:\n", poly->num_vertices);
  for (int i = 0; i < poly->num_vertices; i++) {
    print_point(&poly->vertices[i]);
  }
  printf("\n");
}

// Function to calculate the distance between two points
double distance(Point *p1, Point *p2) {
  return sqrt(pow(p2->x - p1->x, 2) + pow(p2->y - p1->y, 2));
}

// Function to check if two line segments intersect
int intersect(LineSegment *ls1, LineSegment *ls2) {
  // Check if the two line segments are parallel
  double dx1 = ls1->p2.x - ls1->p1.x;
  double dy1 = ls1->p2.y - ls1->p1.y;
  double dx2 = ls2->p2.x - ls2->p1.x;
  double dy2 = ls2->p2.y - ls2->p1.y;
  if (dx1 * dy2 == dx2 * dy1) {
    return 0;
  }

  // Check if the two line segments intersect
  double t1 = ((ls2->p1.x - ls1->p1.x) * dy2 - (ls2->p1.y - ls1->p1.y) * dx2) / (dx1 * dy2 - dx2 * dy1);
  double t2 = ((ls1->p1.x - ls2->p1.x) * dy1 - (ls1->p1.y - ls2->p1.y) * dx1) / (dx1 * dy2 - dx2 * dy1);
  if (t1 >= 0.0 && t1 <= 1.0 && t2 >= 0.0 && t2 <= 1.0) {
    return 1;
  } else {
    return 0;
  }
}

// Function to check if a point is inside a polygon
int point_in_polygon(Point *p, Polygon *poly) {
  // Check if the point is on a vertex
  for (int i = 0; i < poly->num_vertices; i++) {
    if (p->x == poly->vertices[i].x && p->y == poly->vertices[i].y) {
      return 1;
    }
  }

  // Check if the point is on an edge
  for (int i = 0; i < poly->num_vertices; i++) {
    LineSegment ls1 = {poly->vertices[i], poly->vertices[(i + 1) % poly->num_vertices]};
    if (distance(p, &ls1.p1) < 1e-6 || distance(p, &ls1.p2) < 1e-6) {
      return 1;
    }
  }

  // Check if the point is inside the polygon
  int num_intersections = 0;
  for (int i = 0; i < poly->num_vertices; i++) {
    LineSegment ls1 = {poly->vertices[i], poly->vertices[(i + 1) % poly->num_vertices]};
    LineSegment ls2 = {*p, {p->x + 1.0, p->y}};
    if (intersect(&ls1, &ls2)) {
      num_intersections++;
    }
  }
  if (num_intersections % 2 == 1) {
    return 1;
  } else {
    return 0;
  }
}

int main() {
  // Create a few points
  Point p1 = *new_point(0.0, 0.0);
  Point p2 = *new_point(1.0, 0.0);
  Point p3 = *new_point(0.0, 1.0);
  Point p4 = *new_point(0.5, 0.5);

  // Create a few line segments
  LineSegment ls1 = *new_line_segment(&p1, &p2);
  LineSegment ls2 = *new_line_segment(&p2, &p3);
  LineSegment ls3 = *new_line_segment(&p3, &p1);

  // Create a polygon
  Polygon poly = *new_polygon(4, (Point[]){p1, p2, p3, p4});

  // Print the points, line segments, and polygon
  printf("Points:\n");
  print_point(&p1);
  print_point(&p2);
  print_point(&p3);
  print_point(&p4);
  printf("\n");

  printf("Line segments:\n");
  print_line_segment(&ls1);
  print_line_segment(&ls2);
  print_line_segment(&ls3);
  printf("\n");

  printf("Polygon:\n");
  print_polygon(&poly);
  printf("\n");

  // Check if the line segments intersect
  if (intersect(&ls1, &ls2)) {
    printf("Line segments ls1 and ls2 intersect.\n");
  } else {
    printf("Line segments ls1 and ls2 do not intersect.\n");
  }

  // Check if the point is inside the polygon
  if (point_in_polygon(&p4, &poly)) {
    printf("Point p4 is inside the polygon.\n");
  } else {
    printf("Point p4 is not inside the polygon.\n");
  }

  return 0;
}