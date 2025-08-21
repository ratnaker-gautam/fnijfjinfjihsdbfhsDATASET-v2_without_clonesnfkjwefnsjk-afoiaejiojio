//Falcon2-11B DATASET v1.0 Category: Simulation of the Solar System ; Style: cheerful
#include <stdio.h>
#include <math.h>

#define PI 3.14159

int main() {
    int i, j, k;
    float x, y, z, r, s, t, a, b, c;
    float angle;
    int n;

    printf("Welcome to the Solar System Simulator!\n");

    printf("Please enter the number of planets: ");
    scanf("%d", &n);

    printf("Please enter the coordinates of planet 1:\n");
    scanf("%f %f %f", &x, &y, &z);
    printf("Planet 1 is at (%f, %f, %f)\n", x, y, z);

    for (i = 1; i <= n; i++) {
        printf("Please enter the coordinates of planet %d:\n", i);
        scanf("%f %f %f", &x, &y, &z);
        printf("Planet %d is at (%f, %f, %f)\n", i, x, y, z);
    }

    printf("Please enter the orbital radius of planet 1:\n");
    scanf("%f", &r);

    printf("Please enter the orbital radius of planet %d:\n", n);
    scanf("%f", &s);

    for (i = 1; i <= n; i++) {
        for (j = 1; j <= n; j++) {
            for (k = 1; k <= n; k++) {
                printf("Please enter the angle between planet %d and planet %d:\n", i, j);
                scanf("%f", &angle);
                printf("The angle between planet %d and planet %d is %f\n", i, j, angle);
            }
        }
    }

    for (i = 1; i <= n; i++) {
        a = sqrt(pow(x, 2) + pow(y, 2) + pow(z, 2));
        b = r * a;
        c = s * a;
        t = atan2(y, x);
        angle = 2 * PI * t;

        printf("Planet %d is at (%f, %f, %f)\n", i, x, y, z);
        printf("The distance between planet %d and the Sun is %f\n", i, a);
        printf("The distance between planet %d and planet %d is %f\n", i, j, b);
        printf("The distance between planet %d and planet %d is %f\n", i, k, c);
        printf("The angle between planet %d and planet %d is %f\n", i, j, angle);
    }

    printf("Thank you for using the Solar System Simulator! Have a nice day!\n");
    return 0;
}