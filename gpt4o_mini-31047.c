//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <X11/Xlib.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITER 1000

typedef struct {
    int start_row;
    int end_row;
    unsigned char *image;
} ThreadData;

void *draw_mandelbrot(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    unsigned char *image = data->image;

    for (int y = data->start_row; y < data->end_row; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            double zx = 1.5 * (x - WIDTH / 2) / (0.5 * WIDTH);
            double zy = (y - HEIGHT / 2) / (0.5 * HEIGHT);
            int iter = 0;
            while (zx * zx + zy * zy < 4.0 && iter < MAX_ITER) {
                double tmp = zx * zx - zy * zy + -0.7; // Change this for different fractal shapes
                zy = 2.0 * zx * zy + 0.27015;
                zx = tmp;
                iter++;
            }

            int color = (iter == MAX_ITER) ? 0 : (iter * 255 / MAX_ITER);
            image[(y * WIDTH + x) * 3 + 0] = color; // Red
            image[(y * WIDTH + x) * 3 + 1] = 0;     // Green
            image[(y * WIDTH + x) * 3 + 2] = color; // Blue
        }
    }
    return NULL;
}

void create_image(unsigned char *image) {
    // Initialize X11
    Display *display = XOpenDisplay(NULL);
    if (display == NULL) {
        fprintf(stderr, "Error: Cannot open display\n");
        exit(1);
    }

    Window window = XCreateSimpleWindow(display, DefaultRootWindow(display), 0, 0, WIDTH, HEIGHT, 1, 0, 0);
    XMapWindow(display, window);
    XFlush(display);

    // Create a graphics context
    GC gc = XCreateGC(display, window, 0, 0);
    XImage *ximage = XCreateImage(display, DefaultVisual(display, 0), 24, ZPixmap, 0, (char *)image, WIDTH, HEIGHT, 32, 0);

    // Draw image in the window
    XPutImage(display, window, gc, ximage, 0, 0, 0, 0, WIDTH, HEIGHT);
    XFlush(display);

    // Wait for user to close the window
    getchar();

    // Cleanup
    XDestroyImage(ximage);
    XFreeGC(display, gc);
    XDestroyWindow(display, window);
    XCloseDisplay(display);
}

int main() {
    unsigned char *image = (unsigned char *)malloc(WIDTH * HEIGHT * 3);
    if (image == NULL) {
        fprintf(stderr, "Error: Memory allocation failed\n");
        return 1;
    }

    int thread_count = 8; // Number of threads
    pthread_t threads[thread_count];
    ThreadData thread_data[thread_count];

    // Split workload among threads
    for (int i = 0; i < thread_count; i++) {
        thread_data[i].start_row = (HEIGHT / thread_count) * i;
        thread_data[i].end_row = (HEIGHT / thread_count) * (i + 1);
        thread_data[i].image = image;
        pthread_create(&threads[i], NULL, draw_mandelbrot, (void *)&thread_data[i]);
    }

    // Wait for all threads to finish
    for (int i = 0; i < thread_count; i++) {
        pthread_join(threads[i], NULL);
    }

    create_image(image);

    free(image);
    return 0;
}