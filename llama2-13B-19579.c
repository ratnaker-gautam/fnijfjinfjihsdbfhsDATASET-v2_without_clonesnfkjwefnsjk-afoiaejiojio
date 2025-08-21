//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PI 3.14159

int main() {
    int x, y, z;
    float avg, max, min;
    char str[50];

    srand(time(NULL));

    printf("Welcome to the Peaceful Arithmetic Garden!\n");

    // 1. Calculate the average of three numbers
    x = rand() % 100;
    y = rand() % 100;
    z = rand() % 100;
    avg = (x + y + z) / 3;
    printf("The average of x, y, and z is: %f\n", avg);

    // 2. Find the maximum of three numbers
    x = rand() % 100;
    y = rand() % 100;
    z = rand() % 100;
    max = x;
    if (y > max) {
        max = y;
    }
    if (z > max) {
        max = z;
    }
    printf("The maximum of x, y, and z is: %d\n", max);

    // 3. Find the minimum of three numbers
    x = rand() % 100;
    y = rand() % 100;
    z = rand() % 100;
    min = x;
    if (y < min) {
        min = y;
    }
    if (z < min) {
        min = z;
    }
    printf("The minimum of x, y, and z is: %d\n", min);

    // 4. Calculate the area of a circle
    int radius = rand() % 10;
    avg = PI * radius * radius;
    printf("The area of the circle with radius %d is: %f\n", radius, avg);

    // 5. Print a peaceful message
    strcpy(str, "May the arithmetic be with you!");
    printf("%s\n", str);

    return 0;
}