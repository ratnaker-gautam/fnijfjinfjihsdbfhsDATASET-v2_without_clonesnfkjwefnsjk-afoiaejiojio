//MISTRAL-7B DATASET v1.0 Category: Geometric algorithms ; Style: Ken Thompson
#define WIDTH 512
#define HEIGHT 512
#define MAX_ITER 1024

typedef struct { double x, y; } complex;

complex add(complex a, complex b) {
    complex c;
    c.x = a.x + b.x;
    c.y = a.y + b.y;
    return c;
}

complex mul(complex a, complex b) {
    complex c;
    c.x = a.x * b.x - a.y * b.y;
    c.y = a.x * b.y + a.y * b.x;
    return c;
}

complex pow2(complex z) {
    complex w;
    for (int i = 0; i < 4; i++) w = mul(w, z);
    return w;
}

void mandelbrot(void) {
    complex z0, z, c;
    int x, y, iter;

    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            z0.x = 2.0 * (x - WIDTH / 2.0) / (WIDTH / 2.0);
            z0.y = (y - HEIGHT / 2.0) / (HEIGHT / 2.0);
            z = z0;
            iter = 0;

            while (iter < MAX_ITER && fabs(z.x * z.x + z.y * z.y) < 4.0) {
                c = pow2(z);
                z = add(z, c);
                iter++;
            }

            putchar(iter >= MAX_ITER ? '.' : iter + '0');
        }
        putchar('\n');
    }
}

int main() {
    mandelbrot();
    return 0;
}