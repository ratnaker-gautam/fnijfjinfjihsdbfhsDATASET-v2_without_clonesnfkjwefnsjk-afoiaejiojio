//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: optimized
#include <stdio.h>
#include <math.h>
#include <time.h>

#define M 1000000
#define N 1000

int main() {
    double a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p, q, r, s, t, u, v, w, x, y, z;
    int count = 0;

    // Generate a random matrix of size M x N
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            a = drand48() * 2 - 1;
            b = drand48() * 2 - 1;
            c = a * b;
            d = a + b;
            e = a * d;
            f = b * d;
            g = e + f;
            h = e - f;
            i = g * h;
            j = i * h;
            k = i * g;
            l = k * h;
            m = l * i;
            n = m * h;
            o = n * i;
            p = o * h;
            q = p * i;
            r = q * h;
            s = r * i;
            t = s * h;
            u = t * i;
            v = u * h;
            w = v * i;
            x = w * h;
            y = x * i;
            z = y * h;
            count++;
        }
    }

    // Calculate the determinant of the matrix
    double det = 1;
    for (int i = 0; i < M; i++) {
        det *= (i == 0) ? 1 : -h;
    }
    det *= (M == 2) ? 1 : -h;

    // Print the determinant and the number of non-zero elements
    printf("Determinant of the matrix: %f\n", det);
    printf("Number of non-zero elements: %d\n", count);

    return 0;
}