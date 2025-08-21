//GPT-4o-mini DATASET v1.0 Category: Math exercise ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159

void drawCircle(float radius);
void drawSquare(float side);
void drawRectangle(float length, float width);
void drawTriangle(float base, float height);
void clearScreen();

int main() {
    int choice;
    float radius, side, length, width, base, height;

    do {
        clearScreen();
        printf("Welcome to the Shape Shifter Program!\n");
        printf("Choose a shape to draw:\n");
        printf("1. Circle\n");
        printf("2. Square\n");
        printf("3. Rectangle\n");
        printf("4. Triangle\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter the radius of the circle: ");
                scanf("%f", &radius);
                printf("\nDrawing Circle:\n");
                drawCircle(radius);
                break;
            case 2:
                printf("Enter the side length of the square: ");
                scanf("%f", &side);
                printf("\nDrawing Square:\n");
                drawSquare(side);
                break;
            case 3:
                printf("Enter the length of the rectangle: ");
                scanf("%f", &length);
                printf("Enter the width of the rectangle: ");
                scanf("%f", &width);
                printf("\nDrawing Rectangle:\n");
                drawRectangle(length, width);
                break;
            case 4:
                printf("Enter the base of the triangle: ");
                scanf("%f", &base);
                printf("Enter the height of the triangle: ");
                scanf("%f", &height);
                printf("\nDrawing Triangle:\n");
                drawTriangle(base, height);
                break;
            case 5:
                printf("Exiting the program. Goodbye!\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
                break;
        }
        printf("\nPress Enter to continue...");
        while (getchar() != '\n'); // to consume any remaining newline character
        getchar(); // wait for enter
    } while (choice != 5);

    return 0;
}

void drawCircle(float radius) {
    for (int i = 0; i <= radius * 2; i++) {
        for (int j = 0; j <= radius * 2; j++) {
            float distance = sqrt(pow(i - radius, 2) + pow(j - radius, 2));
            if (distance < radius + 0.5 && distance > radius - 0.5) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void drawSquare(float side) {
    for (int i = 0; i < side; i++) {
        for (int j = 0; j < side; j++) {
            printf("* ");
        }
        printf("\n");
    }
}

void drawRectangle(float length, float width) {
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < length; j++) {
            printf("* ");
        }
        printf("\n");
    }
}

void drawTriangle(float base, float height) {
    for (int i = 1; i <= height; i++) {
        for (int j = 1; j <= base; j++) {
            if (j >= (base / 2 + 1 - (float)i * (base / (2 * height))) && 
                j <= (base / 2 - 1 + (float)i * (base / (2 * height)))) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void clearScreen() {
    // Clear the terminal screen
    printf("\033[H\033[J");
}