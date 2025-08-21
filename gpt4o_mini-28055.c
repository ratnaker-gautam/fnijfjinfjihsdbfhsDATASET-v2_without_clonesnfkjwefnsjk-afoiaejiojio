//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_LINE 1024
#define SHAPE_BUFFER 64

void print_horizontal_line(int length) {
    for (int i = 0; i < length; ++i) {
        printf("-");
    }
    printf("\n");
}

void print_shape(const char *data, const char *shape) {
    int length = strlen(data);
    if (strcmp(shape, "square") == 0) {
        for (int i = 0; i < length; i++) {
            for (int j = 0; j < length; j++) {
                printf("%c ", data[i]);
            }
            printf("\n");
        }
    } else if (strcmp(shape, "triangle") == 0) {
        for (int i = 0; i < length; i++) {
            for (int j = 0; j <= i; j++) {
                printf("%c ", data[j]);
            }
            printf("\n");
        }
    } else if (strcmp(shape, "reverse_triangle") == 0) {
        for (int i = length; i > 0; i--) {
            for (int j = 0; j < i; j++) {
                printf("%c ", data[j]);
            }
            printf("\n");
        }
    } else {
        printf("Shape not recognized\n");
    }
}

void transform_text(const char *input, char *output) {
    int i = 0, j = 0;

    while (input[i] != '\0') {
        if (input[i] != ' ') {
            output[j++] = input[i];
        }
        i++;
    }
    output[j] = '\0';
}

int main() {
    char input[MAX_LINE];
    char transformed[MAX_LINE];
    char shape[SHAPE_BUFFER];
    
    printf("Enter a line of text: ");
    if (fgets(input, MAX_LINE, stdin) != NULL) {
        input[strcspn(input, "\n")] = '\0'; // Remove newline character
    }
    
    // Prompt user for preferred shape
    printf("Choose a shape (square, triangle, reverse_triangle): ");
    fgets(shape, SHAPE_BUFFER, stdin);
    shape[strcspn(shape, "\n")] = '\0'; // Remove newline character

    transform_text(input, transformed);
    
    printf("\nTransformed text: %s\n", transformed);
    printf("\nDisplaying shape:\n");
    
    print_shape(transformed, shape);

    // Delay for aesthetics
    sleep(2);
    
    // Create a modified version with alternating uppercase/lowercase
    char alternate_case[MAX_LINE];
    for (int k = 0; k < strlen(transformed); k++) {
        alternate_case[k] = (k % 2 == 0) ? toupper(transformed[k]) : tolower(transformed[k]);
    }
    alternate_case[strlen(transformed)] = '\0'; // Null-terminate

    printf("\nDisplaying shape with alternating case:\n");
    print_shape(alternate_case, shape);

    return 0;
}