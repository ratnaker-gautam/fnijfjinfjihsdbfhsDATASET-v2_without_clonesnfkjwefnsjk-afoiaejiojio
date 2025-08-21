//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH  80
#define HEIGHT 24

#define MAX_ROOMS 10

typedef struct {
    int x, y, w, h;
} Rect;

typedef struct {
    Rect rect;
    int n_doors;
    int doors[4];
} Room;

Room rooms[MAX_ROOMS];
int n_rooms = 0;

int map[WIDTH][HEIGHT];

void init_map() {
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            map[x][y] = 0;
        }
    }
}

void print_map() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            switch (map[x][y]) {
                case 0: printf(" "); break;
                case 1: printf("#"); break;
                case 2: printf("."); break;
                case 3: printf("+"); break;
            }
        }
        printf("\n");
    }
}

Rect random_rect() {
    Rect rect;
    rect.x = rand() % (WIDTH - 4) + 2;
    rect.y = rand() % (HEIGHT - 4) + 2;
    rect.w = rand() % (WIDTH - rect.x - 2) + 2;
    rect.h = rand() % (HEIGHT - rect.y - 2) + 2;
    return rect;
}

int rect_intersects(Rect r1, Rect r2) {
    return !(r1.x + r1.w < r2.x || r2.x + r2.w < r1.x || r1.y + r1.h < r2.y || r2.y + r2.h < r1.y);
}

int add_room(Rect rect) {
    if (n_rooms >= MAX_ROOMS) {
        return 0;
    }

    for (int i = 0; i < n_rooms; i++) {
        if (rect_intersects(rect, rooms[i].rect)) {
            return 0;
        }
    }

    rooms[n_rooms].rect = rect;
    rooms[n_rooms].n_doors = 0;

    n_rooms++;

    return 1;
}

void connect_rooms() {
    for (int i = 0; i < n_rooms; i++) {
        for (int j = i + 1; j < n_rooms; j++) {
            int dx = rooms[j].rect.x - rooms[i].rect.x;
            int dy = rooms[j].rect.y - rooms[i].rect.y;
            if (abs(dx) + abs(dy) <= 10) {
                int door1 = rand() % rooms[i].n_doors;
                int door2 = rooms[j].n_doors++;
                rooms[j].doors[door2] = door1;
                rooms[i].doors[door1] = door2;
            }
        }
    }
}

void generate_map() {
    init_map();

    for (int i = 0; i < MAX_ROOMS; i++) {
        Rect rect = random_rect();
        if (add_room(rect)) {
            for (int x = rect.x; x < rect.x + rect.w; x++) {
                for (int y = rect.y; y < rect.y + rect.h; y++) {
                    map[x][y] = 1;
                }
            }
        }
    }

    connect_rooms();

    for (int i = 0; i < n_rooms; i++) {
        Rect rect = rooms[i].rect;
        for (int j = 0; j < rooms[i].n_doors; j++) {
            int door = rooms[i].doors[j];
            int x, y;
            switch (door) {
                case 0: x = rect.x; y = rect.y; break;
                case 1: x = rect.x + rect.w - 1; y = rect.y; break;
                case 2: x = rect.x; y = rect.y + rect.h - 1; break;
                case 3: x = rect.x + rect.w - 1; y = rect.y + rect.h - 1; break;
            }
            map[x][y] = 3;
        }
    }

    for (int x = 0; x < WIDTH; x++) {
        map[x][0] = 1;
        map[x][HEIGHT - 1] = 1;
    }

    for (int y = 0; y < HEIGHT; y++) {
        map[0][y] = 1;
        map[WIDTH - 1][y] = 1;
    }
}

int main() {
    srand(time(NULL));

    generate_map();
    print_map();

    return 0;
}