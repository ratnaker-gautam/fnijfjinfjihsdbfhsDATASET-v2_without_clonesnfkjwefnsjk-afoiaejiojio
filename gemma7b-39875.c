//Gemma-7B DATASET v1.0 Category: Game ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>

void morph_shape(int argc, char *argv[]) {
    system("clear");
    printf("I am a shape-shifting program. Please choose a shape:");
    printf("\n");
    printf("1. Circle\n");
    printf("2. Square\n");
    printf("3. Triangle\n");
    printf("4. Hexagon\n");

    int shape_choice = 0;
    scanf("%d", &shape_choice);

    switch (shape_choice) {
        case 1:
            printf("You chose a circle. Here is a circle:");
            printf("\n");
            draw_circle();
            break;
        case 2:
            printf("You chose a square. Here is a square:");
            printf("\n");
            draw_square();
            break;
        case 3:
            printf("You chose a triangle. Here is a triangle:");
            printf("\n");
            draw_triangle();
            break;
        case 4:
            printf("You chose a hexagon. Here is a hexagon:");
            printf("\n");
            draw_hexagon();
            break;
        default:
            printf("Invalid choice. Please try again.");
    }
}

int main() {
    morph_shape(0, NULL);
    return 0;
}

void draw_circle() {
    printf("O");
}

void draw_square() {
    printf("--------");
}

void draw_triangle() {
    printf(" /\n/ | \n|__|");
}

void draw_hexagon() {
    printf("      /\n"
           "     / \n"
           "    / \__\n"
           "   / \__/\n"
           "  / \__/\n"
           "  |__/ \n"
           "  |__|");
}