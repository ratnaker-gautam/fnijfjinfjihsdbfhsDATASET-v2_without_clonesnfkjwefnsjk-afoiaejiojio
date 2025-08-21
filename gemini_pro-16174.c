//GEMINI-pro DATASET v1.0 Category: Error handling ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>

#define SHAPE_SHIFT_ERROR -1

// Rename the error code to something more descriptive
#define SHAPE_SHIFT_ERROR_INVALID_SHAPE 1

// A function pointer to a shape shift function
typedef int (*shape_shift_func)(void);

// A struct to store the shape shift function and the error code
typedef struct {
    shape_shift_func func;
    int error_code;
} shape_shift_ctx;

// A function to shift the shape to a circle
int shape_shift_to_circle(void) {
    printf("Shape shifted to a circle.\n");
    return 0;
}

// A function to shift the shape to a square
int shape_shift_to_square(void) {
    printf("Shape shifted to a square.\n");
    return 0;
}

// A function to shift the shape to a triangle
int shape_shift_to_triangle(void) {
    printf("Shape shifted to a triangle.\n");
    return 0;
}

// A function to get the shape shift function for a given shape
shape_shift_func get_shape_shift_func(int shape) {
    switch (shape) {
        case 0:
            return shape_shift_to_circle;
        case 1:
            return shape_shift_to_square;
        case 2:
            return shape_shift_to_triangle;
        default:
            return NULL;
    }
}

// A function to handle the shape shift error
int handle_shape_shift_error(int error_code) {
    switch (error_code) {
        case SHAPE_SHIFT_ERROR_INVALID_SHAPE:
            printf("Invalid shape.\n");
            break;
        default:
            printf("Unknown error.\n");
            break;
    }
    return error_code;
}

int main(void) {
    // Create a shape shift context
    shape_shift_ctx ctx;

    // Get the shape shift function for a given shape
    ctx.func = get_shape_shift_func(0);

    // Check if the shape shift function is valid
    if (ctx.func == NULL) {
        ctx.error_code = SHAPE_SHIFT_ERROR_INVALID_SHAPE;
        handle_shape_shift_error(ctx.error_code);
        return ctx.error_code;
    }

    // Shift the shape
    int error_code = ctx.func();
    if (error_code != 0) {
        ctx.error_code = error_code;
        handle_shape_shift_error(ctx.error_code);
        return ctx.error_code;
    }

    return 0;
}