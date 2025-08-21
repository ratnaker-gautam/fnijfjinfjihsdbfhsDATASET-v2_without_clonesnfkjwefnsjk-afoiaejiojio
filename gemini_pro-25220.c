//GEMINI-pro DATASET v1.0 Category: Color Code Converter ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Color codes
#define BLACK   "\x1B[30m"
#define RED     "\x1B[31m"
#define GREEN   "\x1B[32m"
#define YELLOW  "\x1B[33m"
#define BLUE    "\x1B[34m"
#define MAGENTA "\x1B[35m"
#define CYAN    "\x1B[36m"
#define WHITE   "\x1B[37m"

// Color code reset
#define RESET   "\x1B[0m"

// Function to convert a color name to its corresponding color code
char *color_code(char *color)
{
    if (!strcmp(color, "black"))   return BLACK;
    if (!strcmp(color, "red"))     return RED;
    if (!strcmp(color, "green"))   return GREEN;
    if (!strcmp(color, "yellow"))  return YELLOW;
    if (!strcmp(color, "blue"))    return BLUE;
    if (!strcmp(color, "magenta")) return MAGENTA;
    if (!strcmp(color, "cyan"))    return CYAN;
    if (!strcmp(color, "white"))   return WHITE;
    return RESET;
}

// Function to print a string in a given color
void print_color(char *color, char *string)
{
    printf("%s%s%s", color_code(color), string, RESET);
}

int main()
{
    // Print a rainbow of colors
    print_color(RED, "RED");
    print_color(GREEN, "GREEN");
    print_color(YELLOW, "YELLOW");
    print_color(BLUE, "BLUE");
    print_color(MAGENTA, "MAGENTA");
    print_color(CYAN, "CYAN");
    print_color(WHITE, "WHITE");

    // Print a message in a random color
    char *colors[] = {BLACK, RED, GREEN, YELLOW, BLUE, MAGENTA, CYAN, WHITE};
    int index = rand() % 8;
    print_color(colors[index], "This is a random color!");

    return 0;
}