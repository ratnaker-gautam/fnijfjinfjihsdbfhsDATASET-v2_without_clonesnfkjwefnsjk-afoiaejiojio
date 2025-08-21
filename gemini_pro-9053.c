//GEMINI-pro DATASET v1.0 Category: Image Editor ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <math.h>
#include <SDL2/SDL.h>

#define WIDTH 640
#define HEIGHT 480

typedef struct {
    SDL_Window *window;
    SDL_Renderer *renderer;
    SDL_Texture *texture;
    unsigned char *pixels;
} Image;

Image *image_create(int width, int height) {
    Image *image = malloc(sizeof(Image));
    image->window = SDL_CreateWindow("Image Editor", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, width, height, SDL_WINDOW_SHOWN);
    image->renderer = SDL_CreateRenderer(image->window, -1, SDL_RENDERER_ACCELERATED);
    image->texture = SDL_CreateTexture(image->renderer, SDL_PIXELFORMAT_RGB24, SDL_TEXTUREACCESS_STREAMING, width, height);
    image->pixels = malloc(width * height * sizeof(unsigned char) * 3);
    return image;
}

void image_destroy(Image *image) {
    SDL_DestroyTexture(image->texture);
    SDL_DestroyRenderer(image->renderer);
    SDL_DestroyWindow(image->window);
    free(image->pixels);
    free(image);
}

void image_clear(Image *image) {
    memset(image->pixels, 0, WIDTH * HEIGHT * 3);
}

void image_update(Image *image) {
    SDL_UpdateTexture(image->texture, NULL, image->pixels, WIDTH * 3);
    SDL_RenderClear(image->renderer);
    SDL_RenderCopy(image->renderer, image->texture, NULL, NULL);
    SDL_RenderPresent(image->renderer);
}

void image_draw_pixel(Image *image, int x, int y, unsigned char r, unsigned char g, unsigned char b) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
        return;
    }
    unsigned char *pixel = image->pixels + (y * WIDTH + x) * 3;
    pixel[0] = r;
    pixel[1] = g;
    pixel[2] = b;
}

void image_draw_line(Image *image, int x1, int y1, int x2, int y2, unsigned char r, unsigned char g, unsigned char b) {
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int sx = (x2 - x1) > 0 ? 1 : -1;
    int sy = (y2 - y1) > 0 ? 1 : -1;
    int err = dx - dy;
    while (x1 != x2 || y1 != y2) {
        image_draw_pixel(image, x1, y1, r, g, b);
        int e2 = 2 * err;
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

void image_draw_circle(Image *image, int x, int y, int radius, unsigned char r, unsigned char g, unsigned char b) {
    int x0 = x;
    int y0 = y;
    int x1 = x + radius;
    int y1 = y;
    int dx = x1 - x0;
    int dy = y1 - y0;
    int err = dx - dy;
    while (x0 < x1) {
        image_draw_pixel(image, x0, y0, r, g, b);
        image_draw_pixel(image, x0, y1, r, g, b);
        int e2 = 2 * err;
        if (e2 > -dy) {
            err -= dy;
            x0++;
        }
        if (e2 < dx) {
            err += dx;
            y0++;
            y1--;
        }
    }
}

void image_draw_rectangle(Image *image, int x1, int y1, int x2, int y2, unsigned char r, unsigned char g, unsigned char b) {
    image_draw_line(image, x1, y1, x2, y1, r, g, b);
    image_draw_line(image, x2, y1, x2, y2, r, g, b);
    image_draw_line(image, x2, y2, x1, y2, r, g, b);
    image_draw_line(image, x1, y2, x1, y1, r, g, b);
}

int main(void) {
    Image *image = image_create(WIDTH, HEIGHT);
    bool running = true;
    while (running) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            switch (event.type) {
                case SDL_QUIT:
                    running = false;
                    break;
                case SDL_MOUSEBUTTONDOWN:
                    if (event.button.button == SDL_BUTTON_LEFT) {
                        image_draw_pixel(image, event.button.x, event.button.y, 255, 0, 0);
                    } else if (event.button.button == SDL_BUTTON_RIGHT) {
                        image_clear(image);
                    }
                    break;
                case SDL_MOUSEMOTION:
                    if (SDL_GetMouseState(NULL, NULL) & SDL_BUTTON(SDL_BUTTON_LEFT)) {
                        image_draw_pixel(image, event.motion.x, event.motion.y, 255, 0, 0);
                    }
                    break;
            }
        }
        image_update(image);
    }
    image_destroy(image);
    return 0;
}