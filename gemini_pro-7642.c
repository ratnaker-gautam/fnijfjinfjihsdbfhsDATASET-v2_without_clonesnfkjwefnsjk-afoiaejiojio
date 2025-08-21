//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: funny
// In the realm of shapes, where angles dance,
// Prepare your eyes for a comical trance.

#include <stdio.h>
#include <math.h>

// Define our playful shapes
typedef struct {
    float x, y;  // Coordinates, ahoy!
} Point;

typedef struct {
    Point center;
    float radius;  // Round and round it goes
} Circle;

// Prototypes, our guiding light,
// For functions that'll make our shapes take flight.
Circle hilariousCircle(Point center, float radius);
Point jollyPoint(float x, float y);
int isPointInCircle(Circle circle, Point point);
float calculateArea(Circle circle);
void printCircleInfo(Circle circle);

// Main function, where the fun begins,
// With shapes and laughter, where the laughter wins.
int main() {
    // Create a merry-go-round of points
    Point pointA = jollyPoint(3.14, 1.618);
    Point pointB = jollyPoint(0.5, -2.718);

    // Summon a circle, full of glee,
    // With a center at pointA and radius, see?
    Circle circle1 = hilariousCircle(pointA, 5.236);

    // Is pointB within this circle's domain?
    int inside = isPointInCircle(circle1, pointB);
    printf("Is B inside the circle? %s\n", inside ? "Aye!" : "Nay!");

    // Calculate the area, a number so grand,
    // For this circle, we'll reach out a helping hand.
    float area = calculateArea(circle1);
    printf("Area of the circle: %.2f\n", area);

    // Print the circle's tale, a story so bright,
    // Of its center and radius, a comical sight.
    printCircleInfo(circle1);

    return 0;  // Exit with a chuckle, our mission a blast
}

// Create a circle, a joyful endeavor,
// With a center and radius, a shape that'll never sever.
Circle hilariousCircle(Point center, float radius) {
    Circle circle;
    circle.center = center;
    circle.radius = radius;
    return circle;
}

// A point so merry, a coordinate's delight,
// Its x and y, a dancing pair, so bright.
Point jollyPoint(float x, float y) {
    Point point;
    point.x = x;
    point.y = y;
    return point;
}

// A point within a circle, a question so grand,
// We'll check if it's inside, a truth we'll understand.
int isPointInCircle(Circle circle, Point point) {
    float distance = sqrt(pow(point.x - circle.center.x, 2) + pow(point.y - circle.center.y, 2));
    return distance <= circle.radius;
}

// Calculate the area, a task so immense,
// For this wondrous circle, we'll make sense.
float calculateArea(Circle circle) {
    return M_PI * pow(circle.radius, 2);
}

// Print the circle's details, a story to tell,
// Of its center and radius, a tale we'll yell.
void printCircleInfo(Circle circle) {
    printf("Circle's center: (%.2f, %.2f)\n", circle.center.x, circle.center.y);
    printf("Circle's radius: %.2f\n", circle.radius);
}