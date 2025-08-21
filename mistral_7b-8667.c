//MISTRAL-7B DATASET v1.0 Category: Haunted House Simulator ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define _CRYPT_HAUNTED_HOUSE_SIMULATOR_
#define _CRYPT_STRUCTS_

typedef struct {int x, y, z;} vec3;
typedef struct {int h, s, v;} hsv;
typedef struct {int id, x, y, z, r, g, b, a;} obj;

#define _CRYPT_FUNCTIONS_

void cry_init(void) {
    srand(time(NULL));
}

void cry_randomize(obj *o) {
    o->x = rand() % 10;
    o->y = rand() % 10;
    o->z = rand() % 10;
    o->r = rand() % 256;
    o->g = rand() % 256;
    o->b = rand() % 256;
}

void cry_haunt(obj *o) {
    o->r -= 5;
    o->g += 10;
    o->b -= 15;
}

#define _CRYPT_DATA_

obj haunted_objects[10];

#define _CRYPT_MAIN_

int main() {
    cry_init();

    for (int i = 0; i < 10; i++) {
        cry_randomize(&haunted_objects[i]);
    }

    while (1) {
        for (int i = 0; i < 10; i++) {
            cry_haunt(&haunted_objects[i]);
            printf("Obj %d: RGB(%d, %d, %d)\n", i, haunted_objects[i].r, haunted_objects[i].g, haunted_objects[i].b);
            if (haunted_objects[i].r < 0 || haunted_objects[i].g > 255 || haunted_objects[i].b < 0) {
                printf("Obj %d is haunted!\n", i);
            }
        }
        sleep(1);
    }

    return 0;
}