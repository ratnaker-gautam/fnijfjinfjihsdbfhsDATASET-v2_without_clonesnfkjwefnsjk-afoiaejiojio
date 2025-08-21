//GPT-4o-mini DATASET v1.0 Category: Game ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CMD_LENGTH 20
#define MAX_SHAPES 5

typedef struct {
    char name[20];
    void (*draw)();
} Shape;

void drawCircle() {
    printf("        ***        \n");
    printf("     *       *     \n");
    printf("   *           *   \n");
    printf("   *           *   \n");
    printf("     *       *     \n");
    printf("        ***        \n");
}

void drawSquare() {
    printf(" ***************  \n");
    printf(" *             *  \n");
    printf(" *             *  \n");
    printf(" *             *  \n");
    printf(" *             *  \n");
    printf(" ***************  \n");
}

void drawTriangle() {
    printf("       /\       \n");
    printf("      /  \\      \n");
    printf("     /    \\     \n");
    printf("    /______\\    \n");
}

void drawRectangle() {
    printf(" ******************** \n");
    printf(" *                  *  \n");
    printf(" *                  *  \n");
    printf(" ******************** \n");
}

void drawDiamond() {
    printf("        *        \n");
    printf("       * *       \n");
    printf("      *   *      \n");
    printf("     *     *     \n");
    printf("      *   *      \n");
    printf("       * *       \n");
    printf("        *        \n");
}

Shape shapes[MAX_SHAPES];

void initializeShapes() {
    strcpy(shapes[0].name, "circle");
    shapes[0].draw = drawCircle;

    strcpy(shapes[1].name, "square");
    shapes[1].draw = drawSquare;

    strcpy(shapes[2].name, "triangle");
    shapes[2].draw = drawTriangle;

    strcpy(shapes[3].name, "rectangle");
    shapes[3].draw = drawRectangle;

    strcpy(shapes[4].name, "diamond");
    shapes[4].draw = drawDiamond;
}

void displayMenu() {
    printf("Choose a shape to draw:\n");
    for (int i = 0; i < MAX_SHAPES; i++) {
        printf("%d. %s\n", i + 1, shapes[i].name);
    }
    printf("Enter 'exit' to quit.\n");
}

int main() {
    char command[MAX_CMD_LENGTH];
    initializeShapes();
    
    while (1) {
        displayMenu();
        printf("Enter your choice: ");
        fgets(command, sizeof(command), stdin);
        
        // Remove newline character from input
        command[strcspn(command, "\n")] = 0;

        if (strcmp(command, "exit") == 0) {
            printf("Goodbye!\n");
            break;
        }

        int choice = atoi(command);
        if (choice >= 1 && choice <= MAX_SHAPES) {
            shapes[choice - 1].draw();
        } else {
            printf("Invalid choice. Please try again.\n");
        }

        printf("\n");
    }

    return 0;
}