//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: artistic
// Mathematical Symphony
// A C program that paints numbers with the canvas of ASCII art

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Defining our artistic palette
#define BLUE "\033[1;34m"
#define GREEN "\033[1;32m"
#define RED "\033[1;31m"
#define YELLOW "\033[1;33m"
#define MAGENTA "\033[1;35m"
#define CYAN "\033[1;36m"
#define RESET "\033[0m"

// Our canvas for mathematical masterpieces
char canvas[25][80];

// The brush that paints numbers onto the canvas
void paintNumber(int x, int y, int number) {
    char buffer[10];
    sprintf(buffer, "%d", number);
    for (int i = 0; i < strlen(buffer); i++) {
        canvas[y][x + i] = buffer[i];
    }
}

// A helper function to find the maximum value in an array
int findMax(int arr[], int size) {
    int max = arr[0];
    for (int i = 1; i < size; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }
    return max;
}

// Converting an array of numbers into a histogram
void drawHistogram(int arr[], int size) {
    int max = findMax(arr, size);
    for (int i = 0; i < size; i++) {
        int height = (int) (((double) arr[i] / max) * 20);  // Scale the height based on the maximum value
        for (int j = 0; j < height; j++) {
            canvas[j][i] = '*';
        }
    }
}

// The main function where the artistic journey begins
int main() {
    // Clearing our canvas
    for (int i = 0; i < 25; i++) {
        for (int j = 0; j < 80; j++) {
            canvas[i][j] = ' ';
        }
    }

    // Fibonacci sequence
    int fibonacci[20];
    fibonacci[0] = 0;
    fibonacci[1] = 1;
    for (int i = 2; i < 20; i++) {
        fibonacci[i] = fibonacci[i-1] + fibonacci[i-2];
    }
    
    // Painting the Fibonacci sequence using the GREEN palette
    paintNumber(0, 0, 20);
    drawHistogram(fibonacci, 20);
    printf(GREEN "Fibonacci Sequence:\n\n");

    // Printing our canvas
    for (int i = 0; i < 25; i++) {
        for (int j = 0; j < 80; j++) {
            printf("%c", canvas[i][j]);
        }
        printf("\n");
    }

    return 0;
}