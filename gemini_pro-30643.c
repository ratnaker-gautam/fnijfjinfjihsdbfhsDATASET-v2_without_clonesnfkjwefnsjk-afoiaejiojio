//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>

// For fun and profit
typedef unsigned long long u64;

// Screen buffer
char *screen;
// Screen width and height
int width, height;

// Initialize the screen buffer
void screen_init(int w, int h)
{
	width = w;
	height = h;
	screen = malloc(w * h);
	if (!screen) {
		fprintf(stderr, "Failed to allocate screen buffer\n");
		exit(1);
	}
}

// Set a pixel on the screen
void screen_set(int x, int y, char c)
{
	if (x < 0 || x >= width || y < 0 || y >= height) {
		fprintf(stderr, "Invalid coordinate (%d, %d)\n", x, y);
		return;
	}
	screen[y * width + x] = c;
}

// Clear the screen
void screen_clear()
{
	memset(screen, 0, width * height);
}

// Draw a line from (x1, y1) to (x2, y2)
void screen_line(int x1, int y1, int x2, int y2)
{
	int dx = abs(x2 - x1);
	int dy = abs(y2 - y1);
	int sx = x1 < x2 ? 1 : -1;
	int sy = y1 < y2 ? 1 : -1;
	int err = dx - dy;

	while (x1 != x2 || y1 != y2) {
		screen_set(x1, y1, '*');
		int e2 = err * 2;
		if (e2 > -dy) {
			err -= dy;
			x1 += sx;
		}
		if (e2 < dx) {
			err += dx;
			y1 += sy;
		}
	}
}

// Draw a circle with center (x, y) and radius r
void screen_circle(int x, int y, int r)
{
	int d = 3 - 2 * r;
	int px = 0;
	int py = r;

	while (px <= py) {
		screen_set(x + px, y + py, '*');
		screen_set(x - px, y + py, '*');
		screen_set(x + px, y - py, '*');
		screen_set(x - px, y - py, '*');
		screen_set(x + py, y + px, '*');
		screen_set(x - py, y + px, '*');
		screen_set(x + py, y - px, '*');
		screen_set(x - py, y - px, '*');
		if (d < 0) {
			d += 4 * px + 6;
		} else {
			d += 4 * (px - py) + 10;
			py--;
		}
		px++;
	}
}

// Print the screen buffer to the console
void screen_print()
{
	for (int y = 0; y < height; y++) {
		for (int x = 0; x < width; x++) {
			putchar(screen[y * width + x]);
		}
		putchar('\n');
	}
}

// Free the screen buffer
void screen_free()
{
	free(screen);
}

int main()
{
	// Initialize the screen buffer
	screen_init(80, 24);

	// Clear the screen
	screen_clear();

	// Draw a line from (0, 0) to (79, 23)
	screen_line(0, 0, 79, 23);

	// Draw a circle with center (40, 12) and radius 10
	screen_circle(40, 12, 10);

	// Print the screen buffer to the console
	screen_print();

	// Free the screen buffer
	screen_free();

	return 0;
}