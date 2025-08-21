//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: Dennis Ritchie
#include <complex.h>
#include <math.h>
#include <stdio.h>

typedef double complex C;

typedef struct {
	C c;
	int max;
} FractalParams;

FractalParams params = { .c = 0.78, .max = 100 };

C
mandel(C c, int max) {
	for (int i = 0; i < max; i++) {
		c = c * c + params.c;
		if (cabs(c) > 2) {
			return c;
		}
	}
	return c;
}

void
render(FILE *f, int width, int height, FractalParams *params) {
	double scale = 3.0 / width;
	for (int y = 0; y < height; y++) {
		double cy = 1.5 - scale * y;
		for (int x = 0; x < width; x++) {
			double cx = -2.5 + scale * x;
			C c = mandel(cx + cy * I, params->max);
			double cmag = cabs(c);
			int color = 255 * (1 - log(cmag)) / log(params->max);
			fprintf(f, "%02x%02x%02x ", color, color, color);
		}
		fputc('\n', f);
	}
}

int
main(int argc, char *argv[]) {
	if (argc > 1) {
		params.max = atoi(argv[1]);
	}
	if (argc > 2) {
		params.c = strtol(argv[2], NULL, 0);
	}
	render(stdout, 800, 600, &params);
	return 0;
}