//Falcon2-11B DATASET v1.0 Category: Physics simulation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define GRAVITY 9.8
#define PI 3.14159265

struct Point {
    float x;
    float y;
};

struct Object {
    struct Point position;
    float velocity;
    float acceleration;
};

struct Point point1 = {0.0f, 0.0f};
struct Point point2 = {0.0f, 0.0f};
struct Object object1;
struct Object object2;

int main() {
    object1.position.x = 0.0f;
    object1.position.y = 0.0f;
    object1.velocity = 0.0f;
    object1.acceleration = 0.0f;

    object2.position.x = 0.0f;
    object2.position.y = 0.0f;
    object2.velocity = 0.0f;
    object2.acceleration = 0.0f;

    printf("Romantic physics simulation!\n");

    while (1) {
        object1.velocity += object1.acceleration * 0.01f;
        object1.acceleration += GRAVITY;
        object1.position.x += object1.velocity * cos(PI / 2);
        object1.position.y += object1.velocity * sin(PI / 2);

        object2.velocity += object2.acceleration * 0.01f;
        object2.acceleration += GRAVITY;
        object2.position.x += object2.velocity * cos(PI / 2);
        object2.position.y += object2.velocity * sin(PI / 2);

        if (object1.position.x == object2.position.x && object1.position.y == object2.position.y) {
            printf("Congratulations! You have found your soulmate.\n");
            break;
        }

        printf("%f, %f\n", object1.position.x, object1.position.y);
        printf("%f, %f\n", object2.position.x, object2.position.y);

        printf(" ");
    }

    return 0;
}