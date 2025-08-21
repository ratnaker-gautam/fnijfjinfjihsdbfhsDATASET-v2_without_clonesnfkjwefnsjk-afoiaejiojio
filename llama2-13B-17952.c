//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define EPS 1e-6

void main() {
    int i, j, n, m;
    double x, y, z, w, a, b, c, d, e;
    char op[3];

    // Get the number of operations and the number of variables
    scanf("%d%d", &n, &m);

    // Allocate memory for the variables and the operations
    double *x_arr = (double *)malloc(n * sizeof(double));
    double *y_arr = (double *)malloc(n * sizeof(double));
    double *z_arr = (double *)malloc(n * sizeof(double));
    double *w_arr = (double *)malloc(n * sizeof(double));
    char *op_arr = (char *)malloc(m * sizeof(char));

    // Read the variables and the operations from the input
    for (i = 0; i < n; i++) {
        scanf("%lf%s%lf%s", &x_arr[i], &op[i], &y_arr[i], &op_arr[i]);
    }

    // Perform the operations
    for (i = 0; i < m; i++) {
        switch (op_arr[i]) {
            case '+':
                for (j = 0; j < n; j++) {
                    z_arr[j] = x_arr[j] + y_arr[j];
                }
                break;
            case '-':
                for (j = 0; j < n; j++) {
                    z_arr[j] = x_arr[j] - y_arr[j];
                }
                break;
            case '*':
                for (j = 0; j < n; j++) {
                    z_arr[j] = x_arr[j] * y_arr[j];
                }
                break;
            case '/':
                for (j = 0; j < n; j++) {
                    z_arr[j] = x_arr[j] / y_arr[j];
                }
                break;
            case '%':
                for (j = 0; j < n; j++) {
                    z_arr[j] = fmod(x_arr[j], y_arr[j]);
                }
                break;
            default:
                printf("Invalid operation\n");
                return 1;
        }
    }

    // Print the results
    for (i = 0; i < n; i++) {
        printf("%.6f + %.6f i = %.6f + %.6fi\n", x_arr[i], y_arr[i], z_arr[i], w_arr[i]);
    }

    // Free the memory
    free(x_arr);
    free(y_arr);
    free(z_arr);
    free(w_arr);
    free(op_arr);

    return 0;
}