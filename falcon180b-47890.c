//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define DROPS 200

typedef struct {
    int x, y;
    char c;
} Drop;

void init() {
    srand(time(NULL));
    for(int i=0; i<HEIGHT; i++) {
        for(int j=0; j<WIDTH; j++) {
            printf(" ");
        }
        printf("\n");
    }
}

void draw() {
    for(int i=0; i<HEIGHT; i++) {
        for(int j=0; j<WIDTH; j++) {
            printf(" ");
        }
        printf("\n");
    }
}

void rain(Drop drops[], int count) {
    for(int i=0; i<count; i++) {
        drops[i].y += 1;
        if(drops[i].y >= HEIGHT) {
            drops[i].y = 0;
            drops[i].x += 1;
            if(drops[i].x >= WIDTH) {
                drops[i].x = 0;
            }
        }
        printf("%c", drops[i].c);
    }
}

int main() {
    Drop drops[DROPS];
    for(int i=0; i<DROPS; i++) {
        drops[i].x = rand() % WIDTH;
        drops[i].y = 0;
        drops[i].c = '.';
    }

    init();

    while(1) {
        rain(drops, DROPS);
        usleep(30000); // 30ms
        draw();
    }

    return 0;
}