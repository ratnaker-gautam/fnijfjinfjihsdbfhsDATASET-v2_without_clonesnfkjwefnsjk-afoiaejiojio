//GEMINI-pro DATASET v1.0 Category: Color Code Converter ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Linus Torvalds style color code converter
// Copyright (C) 2023 Linus Torvalds

// Color codes
#define BLACK   "\033[0;30m"
#define RED     "\033[0;31m"
#define GREEN   "\033[0;32m"
#define YELLOW  "\033[0;33m"
#define BLUE    "\033[0;34m"
#define MAGENTA "\033[0;35m"
#define CYAN    "\033[0;36m"
#define WHITE   "\033[0;37m"

// Reset color code
#define RESET   "\033[0m"

// Convert a color string to a color code
char *color_code(const char *color)
{
    if (!strcmp(color, "black")) {
        return BLACK;
    } else if (!strcmp(color, "red")) {
        return RED;
    } else if (!strcmp(color, "green")) {
        return GREEN;
    } else if (!strcmp(color, "yellow")) {
        return YELLOW;
    } else if (!strcmp(color, "blue")) {
        return BLUE;
    } else if (!strcmp(color, "magenta")) {
        return MAGENTA;
    } else if (!strcmp(color, "cyan")) {
        return CYAN;
    } else if (!strcmp(color, "white")) {
        return WHITE;
    } else {
        return RESET;
    }
}

// Convert a color code to a color string
char *color_string(const char *color_code)
{
    if (!strcmp(color_code, BLACK)) {
        return "black";
    } else if (!strcmp(color_code, RED)) {
        return "red";
    } else if (!strcmp(color_code, GREEN)) {
        return "green";
    } else if (!strcmp(color_code, YELLOW)) {
        return "yellow";
    } else if (!strcmp(color_code, BLUE)) {
        return "blue";
    } else if (!strcmp(color_code, MAGENTA)) {
        return "magenta";
    } else if (!strcmp(color_code, CYAN)) {
        return "cyan";
    } else if (!strcmp(color_code, WHITE)) {
        return "white";
    } else {
        return "reset";
    }
}

// Print a string in a color
void print_color(const char *color, const char *string)
{
    printf("%s%s%s", color_code(color), string, RESET);
}

// Main function
int main(void)
{
    // Print a string in each color
    print_color("black", "Black text\n");
    print_color("red", "Red text\n");
    print_color("green", "Green text\n");
    print_color("yellow", "Yellow text\n");
    print_color("blue", "Blue text\n");
    print_color("magenta", "Magenta text\n");
    print_color("cyan", "Cyan text\n");
    print_color("white", "White text\n");

    return 0;
}