//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define WIDTH 80
#define HEIGHT 20
#define COLOR_BLACK "\x1B[30m"
#define COLOR_RED "\x1B[31m"
#define COLOR_GREEN "\x1B[32m"
#define COLOR_YELLOW "\x1B[33m"
#define COLOR_BLUE "\x1B[34m"
#define COLOR_MAGENTA "\x1B[35m"
#define COLOR_CYAN "\x1B[36m"
#define COLOR_WHITE "\x1B[37m"
#define COLOR_RESET "\x1B[0m"

char *get_random_color() {
    int r = rand() % 7;
    switch (r) {
        case 0:
            return COLOR_BLACK;
        case 1:
            return COLOR_RED;
        case 2:
            return COLOR_GREEN;
        case 3:
            return COLOR_YELLOW;
        case 4:
            return COLOR_BLUE;
        case 5:
            return COLOR_MAGENTA;
        case 6:
            return COLOR_CYAN;
        default:
            return COLOR_WHITE;
    }
}

void draw_ascii_art(char *art, char *color) {
    int i = 0;
    while (art[i]) {
        printf("%s%c", color, art[i]);
        i++;
    }
}

int main() {
    srand(time(NULL));
    char *art = "  _____   _     _ _____   _____   _____ \n"
                 " |_   _| | |   | |_   _| |  ___| |  ___| \n"
                 "   | | | | |   |   | | | |___ | |___   \n"
                 "   | | | | |   |   | | |   ___| |   ___| \n"
                 "   | | | | |   |   | | | |   |   | |   | \n"
                 "   | | | | |   |   | | | |   |   | |   | \n"
                 "   |_| |_| |___|   |_| |_|   |_|   |_|   \n";
    char *color = get_random_color();
    draw_ascii_art(art, color);
    return 0;
}