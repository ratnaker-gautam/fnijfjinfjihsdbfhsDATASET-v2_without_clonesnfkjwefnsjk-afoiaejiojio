//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define PI 3.1415926535897932384626

void fft(double *data, int n, int inverse) {
    int i, j, k;
    double theta = 2 * PI / n;
    double w;
    double *even = malloc(n / 2 * sizeof(double));
    double *odd = malloc(n / 2 * sizeof(double));

    for (i = 0; i < n / 2; i++) {
        even[i] = data[2 * i];
        odd[i] = data[2 * i + 1];
    }

    for (i = 0; i < n / 2; i++) {
        for (j = 0; j < n / 2; j++) {
            w = cos(theta * j * i);
            data[j * n + i] = w * even[i] - sin(theta * j * i) * odd[j];
        }
    }

    if (inverse == 1) {
        for (i = 0; i < n / 2; i++) {
            for (j = 0; j < n / 2; j++) {
                w = cos(theta * j * i);
                even[i] += w * data[j * n + i];
                odd[j] += sin(theta * j * i) * data[j * n + i];
            }
        }

        for (i = 0; i < n / 2; i++) {
            data[2 * i] = even[i];
            data[2 * i + 1] = odd[i];
        }
    }

    free(even);
    free(odd);
}

int main() {
    int n, i;
    double *data;

    printf("Enter the length of the signal: ");
    scanf("%d", &n);

    data = malloc(n * sizeof(double));

    for (i = 0; i < n; i++) {
        printf("Enter the value of the signal at index %d: ", i);
        scanf("%lf", &data[i]);
    }

    fft(data, n, 0);

    printf("\nThe signal in the frequency domain:\n");
    for (i = 0; i < n; i++) {
        printf("%lf\n", data[i]);
    }

    free(data);

    return 0;
}