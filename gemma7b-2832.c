//Gemma-7B DATASET v1.0 Category: Geometric algorithms ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void main()
{
    int n, i, j, k, l, perimeter, area;
    float x, y, radius;

    printf("Enter the number of polygons: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++)
    {
        printf("Enter the number of vertices for polygon %d: ", i + 1);
        scanf("%d", &k);

        switch (k)
        {
            case 3:
                printf("Enter the coordinates of the vertices: ");
                scanf("%f %f", &x, &y);
                radius = sqrtf((x - x) * (x - x) + (y - y) * (y - y)) / 2;
                perimeter = 3 * radius;
                area = (1 / 2) * radius * radius * sin(M_PI) * k;
                break;
            case 4:
                printf("Enter the coordinates of the vertices: ");
                scanf("%f %f", &x, &y);
                radius = sqrtf((x - x) * (x - x) + (y - y) * (y - y)) / 2;
                perimeter = 4 * radius;
                area = (1 / 2) * radius * radius * sin(M_PI) * k;
                break;
            case 5:
                printf("Enter the coordinates of the vertices: ");
                scanf("%f %f", &x, &y);
                radius = sqrtf((x - x) * (x - x) + (y - y) * (y - y)) / 2;
                perimeter = 5 * radius;
                area = (1 / 2) * radius * radius * sin(M_PI) * k;
                break;
            default:
                printf("Invalid number of vertices.\n");
                break;
        }

        printf("The perimeter of polygon %d is: %d\n", i + 1, perimeter);
        printf("The area of polygon %d is: %d\n", i + 1, area);
    }

    return 0;
}