//Falcon-180B DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

int main() {
    int n;
    double x, y, r, theta, d, power, max_power = 0;
    double *power_array;

    printf("Enter the number of Wi-Fi access points: ");
    scanf("%d", &n);

    power_array = (double *) malloc(n * sizeof(double));

    for (int i = 0; i < n; i++) {
        printf("Enter the coordinates of access point %d (x y): ", i + 1);
        scanf("%lf %lf", &x, &y);
        printf("Enter the signal strength (r): ");
        scanf("%lf", &r);

        theta = 2 * PI / n * i;
        d = sqrt(pow(x - 0, 2) + pow(y - 0, 2)) - r;

        if (d < 0) {
            power = 0;
        } else {
            power = pow(10, (d / 10));
        }

        power_array[i] = power;

        if (power > max_power) {
            max_power = power;
        }
    }

    printf("\nSignal Strength Analysis:\n");
    printf("---------------------------------\n");
    printf("Access Point\tSignal Strength\n");

    for (int i = 0; i < n; i++) {
        printf("%d\t\t%.2lf\n", i + 1, power_array[i]);
    }

    printf("---------------------------------\n");
    printf("Max Signal Strength: %.2lf\n", max_power);

    free(power_array);

    return 0;
}