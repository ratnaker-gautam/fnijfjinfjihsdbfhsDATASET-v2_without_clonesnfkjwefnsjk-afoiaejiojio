//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

int main() {
    int width, height, max_iter;
    double xmin, xmax, ymin, ymax;
    char filename[50];
    FILE *fp;
    complex double z, c;
    int i, j;

    printf("Enter the filename: ");
    scanf("%s", filename);

    fp = fopen(filename, "w");

    printf("Enter the width: ");
    scanf("%d", &width);

    printf("Enter the height: ");
    scanf("%d", &height);

    printf("Enter the maximum iterations: ");
    scanf("%d", &max_iter);

    printf("Enter the xmin: ");
    scanf("%lf", &xmin);

    printf("Enter the xmax: ");
    scanf("%lf", &xmax);

    printf("Enter the ymin: ");
    scanf("%lf", &ymin);

    printf("Enter the ymax: ");
    scanf("%lf", &ymax);

    fprintf(fp, "P6\n%d %d\n255\n", width, height);

    for (i = 0; i < height; i++) {
        for (j = 0; j < width; j++) {
            z = j*(xmax-xmin)/(double)width + xmin + I*i*(ymax-ymin)/(double)height + ymin;
            c = z;
            int k;
            for (k = 0; k < max_iter && cabs(c) <= 2; k++) {
                c = cpow(c, 2) + z;
            }
            fprintf(fp, "%d %d %d\n", (int)creal(c)*255, (int)cimag(c)*255, k);
        }
    }

    fclose(fp);

    return 0;
}