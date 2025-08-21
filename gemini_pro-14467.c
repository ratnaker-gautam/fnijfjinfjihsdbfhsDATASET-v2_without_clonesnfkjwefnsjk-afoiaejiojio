//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24

struct Room {
    int x1, y1, x2, y2;
};

typedef struct {
    char ch;
    int fgcolor, bgcolor;
    int x, y;
} Glyph;

Glyph glyphs[WIDTH * HEIGHT];

struct Room rooms[10];

void init_glyphs() {
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        glyphs[i].ch = ' ';
        glyphs[i].fgcolor = 0;
        glyphs[i].bgcolor = 0;
    }
}

void draw_room(struct Room room) {
    for (int y = room.y1; y <= room.y2; y++) {
        for (int x = room.x1; x <= room.x2; x++) {
            glyphs[y * WIDTH + x].ch = '#';
            glyphs[y * WIDTH + x].fgcolor = 0x07;
            glyphs[y * WIDTH + x].bgcolor = 0x00;
        }
    }
}

void generate_dungeon() {
    init_glyphs();

    int num_rooms = rand() % 10 + 1;

    for (int i = 0; i < num_rooms; i++) {
        int x1 = rand() % (WIDTH - 4) + 2;
        int y1 = rand() % (HEIGHT - 4) + 2;
        int x2 = x1 + rand() % (WIDTH - x1 - 2) + 2;
        int y2 = y1 + rand() % (HEIGHT - y1 - 2) + 2;
        rooms[i] = (struct Room){x1, y1, x2, y2};
        draw_room(rooms[i]);
    }
}

void draw_glyphs() {
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        printf("\033[%d;%dH\033[38;5;%dm\033[48;5;%dm%c", glyphs[i].y + 1, glyphs[i].x + 1, glyphs[i].fgcolor, glyphs[i].bgcolor, glyphs[i].ch);
    }
}

int main() {
    srand(time(NULL));
    generate_dungeon();
    draw_glyphs();
    return 0;
}