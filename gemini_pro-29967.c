//GEMINI-pro DATASET v1.0 Category: String manipulation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define ABS(x) ((x) < 0 ? -(x) : (x))
#define SQR(x) ((x) * (x))

int main() {
    char *s = "Hello, World!";
    int len = strlen(s);
    int i, j;

    // Matrix Multiplication
    double m1[len][len], m2[len][len], res[len][len];
    for (i = 0; i < len; i++) {
        for (j = 0; j < len; j++) {
            m1[i][j] = rand() % 10;
            m2[i][j] = rand() % 10;
        }
    }
    for (i = 0; i < len; i++) {
        for (j = 0; j < len; j++) {
            res[i][j] = 0;
            for (int k = 0; k < len; k++) {
                res[i][j] += m1[i][k] * m2[k][j];
            }
        }
    }

    // Polynomial Evaluation
    double p[len], x = 2.5;
    for (i = 0; i < len; i++) {
        p[i] = rand() % 10;
    }
    double y = 0;
    for (i = len - 1; i >= 0; i--) {
        y = y * x + p[i];
    }

    // Vector Normalization
    double v[len];
    for (i = 0; i < len; i++) {
        v[i] = rand() % 10;
    }
    double norm = 0;
    for (i = 0; i < len; i++) {
        norm += SQR(v[i]);
    }
    norm = sqrt(norm);
    for (i = 0; i < len; i++) {
        v[i] /= norm;
    }

    // String Transformation
    char t[len];
    for (i = 0; i < len; i++) {
        t[i] = (s[i] >= 'a' && s[i] <= 'z') ? s[i] - 32 : s[i];
    }

    // Output
    printf("Matrix Multiplication:\n");
    for (i = 0; i < len; i++) {
        for (j = 0; j < len; j++) {
            printf("%f ", res[i][j]);
        }
        printf("\n");
    }
    printf("Polynomial Evaluation: %f\n", y);
    printf("Vector Normalization: ");
    for (i = 0; i < len; i++) {
        printf("%f ", v[i]);
    }
    printf("\n");
    printf("String Transformation: %s\n", t);

    return 0;
}