//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: shocked
#include <stdio.h>
#include <math.h>

int main() {
    int n, i;
    double x1, y1, x2, y2, x3, y3, a, b, c, s, area;
    char choice;

    printf("Enter the number of sides of the polygon: ");
    scanf("%d", &n);

    printf("Enter the coordinates of the vertices in clockwise or counterclockwise order:\n");
    for(i = 0; i < n; i++) {
        scanf("%lf %lf", &x1, &y1);
        if(i == 0) {
            x2 = x1;
            y2 = y1;
        } else {
            x3 = x1;
            y3 = y1;
        }
    }

    printf("Enter the letter of the desired calculation:\n");
    printf("A. Area\n");
    printf("S. Side length\n");
    scanf(" %c", &choice);

    switch(choice) {
        case 'A':
            area = 0.0;
            for(i = 0; i < n; i++) {
                a = x2 * y3 - x3 * y2;
                b = x3 * y1 - x1 * y3;
                c = x1 * y2 - x2 * y1;
                s = (a + b + c) / 2.0;
                area += sqrt(s * (s - a) * (s - b) * (s - c));
                x2 = x3;
                x3 = x1;
                y2 = y3;
                y3 = y1;
            }
            printf("The area of the polygon is: %.2lf\n", area);
            break;

        case 'S':
            if(n == 3) {
                printf("The side length of the triangle is: %.2lf\n", sqrt(pow(x2 - x1, 2.0) + pow(y2 - y1, 2.0)));
            } else if(n == 4) {
                printf("The side length of the rectangle is: %.2lf\n", sqrt(pow(x2 - x1, 2.0) + pow(y2 - y1, 2.0)));
            } else if(n >= 5 && n <= 8) {
                printf("The side length of the regular %d-gon is: %.2lf\n", n, (2.0 * sqrt(3.0)) / (n * cos(M_PI / n)));
            } else {
                printf("Invalid number of sides.\n");
            }
            break;

        default:
            printf("Invalid choice.\n");
    }

    return 0;
}