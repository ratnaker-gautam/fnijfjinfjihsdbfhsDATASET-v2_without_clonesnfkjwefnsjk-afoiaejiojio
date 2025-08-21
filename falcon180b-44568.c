//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the maximum number of characters in a line
#define MAX_LINE_LENGTH 80

// Function to calculate the distance between two points
double distance(double x1, double y1, double x2, double y2) {
    return sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2));
}

// Function to generate ASCII art for a given equation
void generate_ascii_art(char* equation, int width, int height) {
    FILE* fp = fopen("ascii_art.txt", "w");

    // Calculate the scaling factor for the equation
    double scale_factor = ((double)height - 2) / (fabs(atoi(equation)) * 2);

    // Calculate the coordinates of the two points on the line
    double x1 = -fabs(atoi(equation)) / 2;
    double y1 = (height - 2) / 2;
    double x2 = fabs(atoi(equation)) / 2;
    double y2 = (height - 2) / 2;

    // Calculate the number of pixels between the two points
    int num_pixels = (int)round(distance(x1, y1, x2, y2) * scale_factor);

    // Calculate the width of each pixel
    double pixel_width = ((double)width - 2) / num_pixels;

    // Print the header of the ASCII art file
    fprintf(fp, "P2\n%d %d\n255\n", width, height);

    // Print the ASCII art for the equation
    for (int i = 0; i < num_pixels; i++) {
        double x = x1 + i * pixel_width;
        double y = y1 + (fabs(atoi(equation)) - distance(x1, y1, x, y2)) / (fabs(atoi(equation)) * 2);
        int color = (int)round(255 * (1 - distance(x, y, x2, y2) / distance(x1, y1, x2, y2)));
        fprintf(fp, "%d %d %d\n", (int)round(x), (int)round(y), color);
    }

    // Close the ASCII art file
    fclose(fp);
}

int main() {
    char equation[100];
    int width, height;

    // Get the equation and dimensions from the user
    printf("Enter the equation: ");
    scanf("%s", equation);
    printf("Enter the width: ");
    scanf("%d", &width);
    printf("Enter the height: ");
    scanf("%d", &height);

    // Generate the ASCII art for the equation
    generate_ascii_art(equation, width, height);

    // Print a message to the user
    printf("ASCII art generated and saved to ascii_art.txt\n");

    return 0;
}