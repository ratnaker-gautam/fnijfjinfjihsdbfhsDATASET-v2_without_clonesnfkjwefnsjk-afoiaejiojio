//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>
#include <X11/Xlib.h>
#include <unistd.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITER 1000

// Function to map coordinates from pixel space to complex space
double complex map_to_complex(int x, int y) {
    double real = (double)x / WIDTH * 3.0 - 2.0; // Scale to [-2, 1]
    double imag = (double)y / HEIGHT * 2.0 - 1.0; // Scale to [-1, 1]
    return real + imag * I; // Return complex number
}

// Function to compute the number of iterations for the Mandelbrot set
int mandelbrot(double complex c) {
    double complex z = 0;
    int iter = 0;

    while (cabs(z) <= 2.0 && iter < MAX_ITER) {
        z = z * z + c;
        iter++;
    }
    
    return iter;
}

// Function to set pixel color based on the iteration count
unsigned long get_color(int iter) {
    if (iter == MAX_ITER) return 0; // Black for points in the Mandelbrot set
    return (iter % 256) * 65536 + (iter % 128) * 256; // A simple color scheme
}

// Function to draw the Mandelbrot set on the X11 window
void draw_mandelbrot(Display *display, Window window) {
    XSetWindowAttributes attribs;
    attribs.background_pixel = WhitePixel(display, DefaultScreen(display));
    XChangeWindowAttributes(display, window, CWBackPixel, &attribs);

    // Create a graphics context
    GC gc = XCreateGC(display, window, 0, NULL);
    XFlush(display);

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double complex c = map_to_complex(x, y);
            int iter = mandelbrot(c);
            unsigned long color = get_color(iter);
            XSetForeground(display, gc, color);
            XDrawPoint(display, window, gc, x, y);
        }
    }
    
    XFreeGC(display, gc); // Free graphics context
}

// Main function to create the window and invoke drawing
int main() {
    Display *display = XOpenDisplay(NULL);
    if (display == NULL) {
        fprintf(stderr, "Error: Unable to open X display\n");
        return 1;
    }

    Window root = DefaultRootWindow(display);
    Window window = XCreateSimpleWindow(display, root, 0, 0, WIDTH, HEIGHT, 0, 0, WhitePixel(display, DefaultScreen(display)));
    XMapWindow(display, window);
    XFlush(display);

    // Draw the Mandelbrot set
    draw_mandelbrot(display, window);
    
    // Event loop to keep the window open
    XEvent event;
    while (1) {
        XNextEvent(display, &event);
        if (event.type == DestroyNotify) break;
    }

    XCloseDisplay(display); // Close display
    return 0;
}