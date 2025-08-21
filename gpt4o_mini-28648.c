//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: future-proof
#include <ncurses.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10

typedef struct {
    int x, y;
} Pacman;

typedef struct {
    int x, y;
    int collected;
} Pellet;

void initialize(Pacman *pacman, Pellet *pellets, int pellet_count) {
    pacman->x = 1;
    pacman->y = 1;
    
    for (int i = 0; i < pellet_count; i++) {
        pellets[i].x = rand() % (WIDTH - 2) + 1;
        pellets[i].y = rand() % (HEIGHT - 2) + 1;
        pellets[i].collected = 0;
    }
}

void draw(Pacman *pacman, Pellet *pellets, int pellet_count) {
    clear();
    mvprintw(pacman->y, pacman->x, "C");
    
    for (int i = 0; i < pellet_count; i++) {
        if (!pellets[i].collected) {
            mvprintw(pellets[i].y, pellets[i].x, ".");
        }
    }
    
    refresh();
}

void update_pacman(Pacman *pacman, int ch) {
    switch(ch) {
        case KEY_UP:
            if (pacman->y > 0) pacman->y--;
            break;
        case KEY_DOWN:
            if (pacman->y < HEIGHT - 1) pacman->y++;
            break;
        case KEY_LEFT:
            if (pacman->x > 0) pacman->x--;
            break;
        case KEY_RIGHT:
            if (pacman->x < WIDTH - 1) pacman->x++;
            break;
    }
}

void check_collision(Pacman *pacman, Pellet *pellets, int pellet_count) {
    for (int i = 0; i < pellet_count; i++) {
        if (!pellets[i].collected && pacman->x == pellets[i].x && pacman->y == pellets[i].y) {
            pellets[i].collected = 1;
        }
    }
}

int main() {
    Pacman pacman;
    int pellet_count = 5;
    Pellet pellets[pellet_count];
    
    initscr();
    noecho();
    curs_set(FALSE);
    keypad(stdscr, TRUE);
    timeout(100); // Set timeout for getch()

    initialize(&pacman, pellets, pellet_count);
    
    while (1) {
        draw(&pacman, pellets, pellet_count);
        int ch = getch();
        
        if (ch == 'q') break; // Quit the game
        
        update_pacman(&pacman, ch);
        check_collision(&pacman, pellets, pellet_count);
        
        if (pellets[0].collected && pellets[1].collected && 
            pellets[2].collected && pellets[3].collected &&
            pellets[4].collected) {
            mvprintw(HEIGHT + 1, 0, "You collected all pellets! Press 'q' to exit.");
            refresh();
        }
    }
    
    endwin(); // End ncurses mode
    return 0;
}