//GPT-4o-mini DATASET v1.0 Category: Math exercise ; Style: romantic
#include <stdio.h>
#include <math.h>

void displayHeart() {
    printf("\n");
    printf("    *****     *****    \n");
    printf("  ********* *********  \n");
    printf(" ***********************\n");
    printf(" *************************\n");
    printf("  *********************  \n");
    printf("   *******************   \n");
    printf("    *****************    \n");
    printf("     ***************     \n");
    printf("       ***********       \n");
    printf("         *******         \n");
    printf("           ***           \n");
    printf("            *            \n");
    printf("\n");
}

double loveEquation(double x) {
    return sqrt(1 - (x * x)); // Equation of a semi-circle romantic shape
}

void romanticPoem() {
    printf("\nIn the quiet of the night, as stars twinkle high,\n");
    printf("My heart beats a rhythm, as sweet as a sigh.\n");
    printf("Like the curves of a heart, symmetric and pure,\n");
    printf("Your essence envelops me, of that I’m sure.\n");
    printf("\n");
}

void createRomanticGraph() {
    double x, y;
    double step = 0.01;

    printf("Plotting the romantic graph on the coordinate plane...\n");

    for (x = -1.0; x <= 1.0; x += step) {
        y = loveEquation(x); // Get value of y from love equation

        // Scaling down the figure for display simplicity
        int scaledY = (int)(y * 40);
        
        // Print x-axis marks
        for (int space = 0; space < 40 + scaledY; space++) {
            printf(" ");
        }
        printf("*\n");
    }
}

int main() {
    printf("Welcome to the Romantic Math Program!\n");
    displayHeart();
    
    romanticPoem();
    
    createRomanticGraph();

    return 0;
}