//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 40
#define HEIGHT 20
#define NUM_CHARACTERS 5

char canvas[HEIGHT][WIDTH];

void initialize_canvas() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            canvas[y][x] = ' ';
        }
    }
}

void draw_pixel(int x, int y, char ch) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        canvas[y][x] = ch;
    }
}

void display_canvas() {
    system("clear"); // clear the terminal for better visibility
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", canvas[y][x]);
        }
        printf("\n");
    }
}

void create_shape(int startX, int startY, char ch) {
    // Creating a simple square shape
    for (int y = 0; y < 3; y++) {
        for (int x = 0; x < 3; x++) {
            draw_pixel(startX + x, startY + y, ch);
        }
    }
}

void fill_area(int startX, int startY, char fillChar) {
    for (int y = startY; y < startY + 3 && y < HEIGHT; y++) {
        for (int x = startX; x < startX + 3 && x < WIDTH; x++) {
            draw_pixel(x, y, fillChar);
        }
    }
}

void parse_command(const char* command) {
    char operation[10];
    int x, y;
    char ch;

    if (sscanf(command, "%s %d %d %c", operation, &x, &y, &ch) == 4) {
        if (strcmp(operation, "draw") == 0) {
            create_shape(x, y, ch);
        } else if (strcmp(operation, "fill") == 0) {
            fill_area(x, y, ch);
        }
    } else {
        printf("Invalid command. Use: draw x y char or fill x y char\n");
    }
}

int main() {
    char command[50];

    initialize_canvas();

    printf("Welcome to the Pixel Art Generator!\n");
    printf("Use the following commands to draw shapes:\n");
    printf("1. draw x y char (draws a 3x3 square)\n");
    printf("2. fill x y char (fills a 3x3 area)\n");
    printf("3. type 'exit' to quit\n");

    while (1) {
        display_canvas();
        printf("Enter command: ");
        fgets(command, sizeof(command), stdin);

        // Remove newline character
        command[strcspn(command, "\n")] = 0;

        if (strcmp(command, "exit") == 0) {
            printf("Exiting the pixel art generator. Goodbye!\n");
            break;
        }

        parse_command(command);
    }

    return 0;
}