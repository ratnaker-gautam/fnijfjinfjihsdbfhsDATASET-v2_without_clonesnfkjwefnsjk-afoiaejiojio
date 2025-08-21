//GPT-4o-mini DATASET v1.0 Category: Pattern printing ; Style: mind-bending
#include <stdio.h>

void print_pyramid(int height) {
    for (int i = 1; i <= height; i++) {
        for (int j = height; j > i; j--) {
            printf(" ");
        }
        for (int k = 1; k <= (2 * i - 1); k++) {
            printf("*");
        }
        printf("\n");
    }
}

void print_inverted_pyramid(int height) {
    for (int i = height; i >= 1; i--) {
        for (int j = height; j > i; j--) {
            printf(" ");
        }
        for (int k = 1; k <= (2 * i - 1); k++) {
            printf("*");
        }
        printf("\n");
    }
}

void print_diamond(int height) {
    print_pyramid(height);
    print_inverted_pyramid(height - 1);
}

void print_triangle(int height) {
    for (int i = 1; i <= height; i++) {
        for (int j = 1; j <= i; j++) {
            printf("* ");
        }
        printf("\n");
    }
}

void print_reversed_triangle(int height) {
    for (int i = height; i >= 1; i--) {
        for (int j = 1; j <= i; j++) {
            printf("* ");
        }
        printf("\n");
    }
}

void print_square(int size) {
    for (int i = 1; i <= size; i++) {
        for (int j = 1; j <= size; j++) {
            printf("* ");
        }
        printf("\n");
    }
}

void print_rectangle(int width, int height) {
    for (int i = 1; i <= height; i++) {
        for (int j = 1; j <= width; j++) {
            printf("* ");
        }
        printf("\n");
    }
}

void print_hourglass(int height) {
    for (int i = height; i >= 1; i--) {
        for (int j = height; j > i; j--) {
            printf(" ");
        }
        for (int k = 1; k <= (2 * i - 1); k++) {
            printf("*");
        }
        printf("\n");
    }
}

void print_butterfly(int height) {
    // Upper wing
    for (int i = 1; i <= height; i++) {
        for (int j = 1; j <= i; j++) {
            printf("*");
        }
        for (int j = 1; j <= 2 * (height - i); j++) {
            printf(" ");
        }
        for (int j = 1; j <= i; j++) {
            printf("*");
        }
        printf("\n");
    }

    // Lower wing
    for (int i = height; i >= 1; i--) {
        for (int j = 1; j <= i; j++) {
            printf("*");
        }
        for (int j = 1; j <= 2 * (height - i); j++) {
            printf(" ");
        }
        for (int j = 1; j <= i; j++) {
            printf("*");
        }
        printf("\n");
    }
}

void print_spiral(int n) {
    int matrix[n][n];
    int row_start = 0, row_end = n - 1, col_start = 0, col_end = n - 1;
    int val = 1;

    while (row_start <= row_end && col_start <= col_end) {
        for (int i = col_start; i <= col_end; i++) {
            matrix[row_start][i] = val++;
        }
        row_start++;
        for (int i = row_start; i <= row_end; i++) {
            matrix[i][col_end] = val++;
        }
        col_end--;
        if (row_start <= row_end) {
            for (int i = col_end; i >= col_start; i--) {
                matrix[row_end][i] = val++;
            }
            row_end--;
        }
        if (col_start <= col_end) {
            for (int i = row_end; i >= row_start; i--) {
                matrix[i][col_start] = val++;
            }
            col_start++;
        }
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

int main() {
    int height = 5, width = 10;
    printf("Pyramid:\n");
    print_pyramid(height);
    
    printf("\nInverted Pyramid:\n");
    print_inverted_pyramid(height);
    
    printf("\nDiamond:\n");
    print_diamond(height);
    
    printf("\nTriangle:\n");
    print_triangle(height);
    
    printf("\nReversed Triangle:\n");
    print_reversed_triangle(height);
    
    printf("\nSquare:\n");
    print_square(height);
    
    printf("\nRectangle:\n");
    print_rectangle(width, height);
    
    printf("\nHourglass:\n");
    print_hourglass(height);
    
    printf("\nButterfly:\n");
    print_butterfly(height);
    
    int spiral_size = 5;
    printf("\nSpiral:\n");
    print_spiral(spiral_size);
    
    return 0;
}