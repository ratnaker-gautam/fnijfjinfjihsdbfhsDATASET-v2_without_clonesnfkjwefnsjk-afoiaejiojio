//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Shape-shifting types
typedef enum {
    SHAPE_CIRCLE,
    SHAPE_SQUARE,
    SHAPE_TRIANGLE,
    SHAPE_UNKNOWN
} ShapeType;

typedef struct {
    ShapeType type;
    char name[20];
} Shape;

// Function prototypes
void sanitize_input(char* str, size_t size);
ShapeType recognize_shape(const char* shape_str);
void display_shape_properties(Shape shape);
void get_user_shape();

int main() {
    printf("Welcome to the Shape Shifter program!\n");
    get_user_shape();
    return 0;
}

// Function to sanitize the user input
void sanitize_input(char* str, size_t size) {
    char* pos;
    // Strip any newline character from input
    if ((pos = strchr(str, '\n')) != NULL) {
        *pos = '\0';
    }
    
    // Remove any unwanted characters
    for (size_t i = 0; i < strlen(str); i++) {
        if (!isalpha(str[i]) && !isspace(str[i])) {
            str[i] = '\0'; // Replace unwanted character with null terminator
            break; // Stop the loop since we've altered the input
        }
    }
    
    // Trim excess size
    str[size - 1] = '\0'; // Ensure string termination
}

// Function to recognize shape type based on input string
ShapeType recognize_shape(const char* shape_str) {
    if (strcasecmp(shape_str, "circle") == 0) {
        return SHAPE_CIRCLE;
    } else if (strcasecmp(shape_str, "square") == 0) {
        return SHAPE_SQUARE;
    } else if (strcasecmp(shape_str, "triangle") == 0) {
        return SHAPE_TRIANGLE;
    } else {
        return SHAPE_UNKNOWN;
    }
}

// Function to display properties of the recognized shape
void display_shape_properties(Shape shape) {
    switch (shape.type) {
        case SHAPE_CIRCLE:
            printf("Shape: %s\n", shape.name);
            printf("Area Formula: π * r^2\n");
            printf("Perimeter Formula: 2 * π * r\n");
            break;
        case SHAPE_SQUARE:
            printf("Shape: %s\n", shape.name);
            printf("Area Formula: side^2\n");
            printf("Perimeter Formula: 4 * side\n");
            break;
        case SHAPE_TRIANGLE:
            printf("Shape: %s\n", shape.name);
            printf("Area Formula: 0.5 * base * height\n");
            printf("Perimeter Formula: side1 + side2 + side3\n");
            break;
        default:
            printf("Shape: Unknown\n");
            printf("Properties: Shape not recognized!\n");
            break;
    }
}

void get_user_shape() {
    char input[50];
    Shape shape;

    printf("Please enter the name of a shape (circle, square, triangle): ");
    if (fgets(input, sizeof(input), stdin) != NULL) {
        sanitize_input(input, sizeof(input));
        shape.type = recognize_shape(input);
        strncpy(shape.name, input, sizeof(shape.name) - 1);
        shape.name[sizeof(shape.name) - 1] = '\0'; // Ensure null termination
        display_shape_properties(shape);
    } else {
        printf("Error reading input.\n");
    }
}