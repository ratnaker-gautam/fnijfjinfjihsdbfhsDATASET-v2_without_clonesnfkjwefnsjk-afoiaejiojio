//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>

#define WIDTH 40
#define HEIGHT 20

void draw_pixel(int x, int y, char pixel) {
    mvprintw(y, x, "%c", pixel);
}

void change_color(int color) {
    if (color == 1)
        attron(COLOR_PAIR(1));
    else if (color == 2)
        attron(COLOR_PAIR(2));
    else
        attron(COLOR_PAIR(3));
}

void draw_grid() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            char pixel = ' ';  // Default empty pixel
            if (x % 4 == 0 && y % 4 == 0)
                pixel = '#'; // Draw grid lines
            
            draw_pixel(x, y, pixel);
        }
    }
}

void draw_futuristic_shape() {
    for (int i = 5; i < 15; i++) {
        change_color(1);
        draw_pixel(10, i, '*');
        draw_pixel(20, i, '*');
    }
    
    for (int x = 10; x < 20; x++) {
        change_color(2);
        draw_pixel(x, 10, 'O');
    }
    
    change_color(3);
    draw_pixel(15, 15, '@');
}

int main() {
    initscr();
    start_color();
    
    init_pair(1, COLOR_CYAN, COLOR_BLACK);
    init_pair(2, COLOR_GREEN, COLOR_BLACK);
    init_pair(3, COLOR_YELLOW, COLOR_BLACK);

    noecho();
    curs_set(FALSE);
    
    draw_grid();  // Draw the grid before additional art
    draw_futuristic_shape();  // Draw the futuristic shape
    
    refresh();  // Update the screen
    sleep(5);  // Pause for 5 seconds to view the art
    endwin();  // End the ncurses mode, restore terminal state

    return 0;
}