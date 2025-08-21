//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: invasive
/*
 * Voronoi Diagram of Points in 2D
 *
 * Written by Sergio Martinez on January 2017.
 *
 * Public domain.
 *
 * Adapted for use with SDL2 in July 2021.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <SDL2/SDL.h>

#define MAX_POINTS 1000
#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600

typedef struct {
    double x, y;
} point_t;

typedef struct {
    double x1, y1, x2, y2;
} line_t;

typedef struct {
    int n;
    point_t *points;
} point_set_t;

void print_point(point_t p) {
    printf("(%g, %g)\n", p.x, p.y);
}

void print_line(line_t l) {
    printf("(%g, %g) -- (%g, %g)\n", l.x1, l.y1, l.x2, l.y2);
}

double distance(point_t p1, point_t p2) {
    return sqrt((p1.x - p2.x) * (p1.x - p2.x) + (p1.y - p2.y) * (p1.y - p2.y));
}

point_set_t generate_random_points(int n) {
    point_set_t ps;
    ps.n = n;
    ps.points = malloc(sizeof(point_t) * n);
    for (int i = 0; i < n; i++) {
        ps.points[i].x = (double)rand() / RAND_MAX * WINDOW_WIDTH;
        ps.points[i].y = (double)rand() / RAND_MAX * WINDOW_HEIGHT;
    }
    return ps;
}

void free_point_set(point_set_t ps) {
    free(ps.points);
}

line_t compute_perpendicular_bisector(point_t p1, point_t p2) {
    line_t l;
    l.x1 = (p1.x + p2.x) / 2;
    l.y1 = (p1.y + p2.y) / 2;
    l.x2 = l.x1 + (p2.y - p1.y);
    l.y2 = l.y1 - (p2.x - p1.x);
    return l;
}

point_set_t compute_voronoi_diagram(point_set_t ps) {
    point_set_t vd;
    vd.n = ps.n;
    vd.points = malloc(sizeof(point_t) * vd.n);
    for (int i = 0; i < vd.n; i++) {
        vd.points[i].x = 0;
        vd.points[i].y = 0;
        for (int j = 0; j < vd.n; j++) {
            if (i != j) {
                line_t l = compute_perpendicular_bisector(ps.points[i], ps.points[j]);
                vd.points[i].x += l.x1;
                vd.points[i].y += l.y1;
            }
        }
        vd.points[i].x /= vd.n - 1;
        vd.points[i].y /= vd.n - 1;
    }
    return vd;
}

void draw_point(SDL_Renderer *renderer, point_t p) {
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderDrawPoint(renderer, (int)p.x, (int)p.y);
}

void draw_line(SDL_Renderer *renderer, line_t l) {
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderDrawLine(renderer, (int)l.x1, (int)l.y1, (int)l.x2, (int)l.y2);
}

void draw_voronoi_diagram(SDL_Renderer *renderer, point_set_t ps, point_set_t vd) {
    for (int i = 0; i < ps.n; i++) {
        draw_point(renderer, ps.points[i]);
    }
    for (int i = 0; i < vd.n; i++) {
        draw_point(renderer, vd.points[i]);
        for (int j = 0; j < vd.n; j++) {
            if (i != j) {
                line_t l = compute_perpendicular_bisector(ps.points[i], ps.points[j]);
                draw_line(renderer, l);
            }
        }
    }
}

int main(int argc, char **argv) {
    SDL_Window *window;
    SDL_Renderer *renderer;
    SDL_Event event;

    // Initialize SDL2
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        fprintf(stderr, "Error initializing SDL2: %s\n", SDL_GetError());
        return 1;
    }

    // Create a window
    window = SDL_CreateWindow("Voronoi Diagram", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_SHOWN);
    if (window == NULL) {
        fprintf(stderr, "Error creating window: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    // Create a renderer
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (renderer == NULL) {
        fprintf(stderr, "Error creating renderer: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    // Seed the random number generator
    srand(time(NULL));

    // Generate a random set of points
    point_set_t ps = generate_random_points(100);

    // Compute the Voronoi diagram
    point_set_t vd = compute_voronoi_diagram(ps);

    // Draw the Voronoi diagram
    draw_voronoi_diagram(renderer, ps, vd);

    // Main event loop
    while (1) {
        // Poll for events
        if (SDL_PollEvent(&event) < 0) {
            fprintf(stderr, "Error polling for events: %s\n", SDL_GetError());
            SDL_DestroyRenderer(renderer);
            SDL_DestroyWindow(window);
            SDL_Quit();
            free_point_set(ps);
            free_point_set(vd);
            return 1;
        }

        // Handle events
        switch (event.type) {
            case SDL_QUIT:
                SDL_DestroyRenderer(renderer);
                SDL_DestroyWindow(window);
                SDL_Quit();
                free_point_set(ps);
                free_point_set(vd);
                return 0;
            case SDL_KEYDOWN:
                if (event.key.keysym.sym == SDLK_SPACE) {
                    // Regenerate the Voronoi diagram
                    free_point_set(ps);
                    ps = generate_random_points(100);
                    free_point_set(vd);
                    vd = compute_voronoi_diagram(ps);
                    draw_voronoi_diagram(renderer, ps, vd);
                }
                break;
        }

        // Render the scene
        SDL_RenderPresent(renderer);
    }

    return 0;
}