//LLAMA2-13B DATASET v1.0 Category: Log analysis ; Style: mathematical
#include <stdio.h>
#include <math.h>

int main() {
    int n, m, k;
    double a, b, c, d;
    char op;

    // Read the number of equations and variables
    scanf("%d%d", &n, &m);

    // Create a 2D array to store the equations
    double (*equations)[m] = malloc(n * sizeof(double[m]));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            scanf("%lf%c", &a, &op);
            if (op == '+') {
                equations[i][j] = a;
            } else if (op == '-') {
                equations[i][j] = -a;
            } else if (op == '*') {
                equations[i][j] = a * (j + 1);
            } else if (op == '/') {
                equations[i][j] = a / (j + 1);
            }
        }
    }

    // Solve the system of equations
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (equations[i][j] == 0) {
                // If the equation is 0, then the solution is infinite
                break;
            }
            // Solve for the variable
            d = equations[i][j];
            if (d > 0) {
                // If the equation is positive, then the solution is positive
                c = 1;
            } else if (d < 0) {
                // If the equation is negative, then the solution is negative
                c = -1;
            } else {
                // If the equation is 0, then the solution is 0
                c = 0;
            }
            // Update the solution
            equations[i][j] = c;
        }
    }

    // Print the solution
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            printf("%.2lf", equations[i][j]);
        }
        printf("\n");
    }

    return 0;
}