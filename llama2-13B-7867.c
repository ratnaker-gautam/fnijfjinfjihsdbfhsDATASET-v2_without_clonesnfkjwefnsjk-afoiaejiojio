//LLAMA2-13B DATASET v1.0 Category: Pattern printing ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define PRINT_COLOUR(colour) \
    printf("%c%c%c", colour[0], colour[1], colour[2])

#define PRINT_SHAPE(shape) \
    printf("%c%c%c", shape[0], shape[1], shape[2])

#define PRINT_ANIMAL(animal) \
    printf("%c%c%c", animal[0], animal[1], animal[2])

#define GET_RANDOM_NUMBER() \
    (rand() % 100)

int main() {
    int i, j, k;
    char colour[3];
    char shape[3];
    char animal[3];

    srand(time(NULL));

    for (i = 0; i < 10; i++) {
        colour[0] = 'R';
        colour[1] = 'G';
        colour[2] = 'B';
        shape[0] = '☻';
        shape[1] = '☼';
        shape[2] = '☯';
        animal[0] = 'L';
        animal[1] = 'I';
        animal[2] = 'O';

        PRINT_COLOUR(colour);
        PRINT_SHAPE(shape);
        PRINT_ANIMAL(animal);

        printf(" ");

        for (j = 0; j < GET_RANDOM_NUMBER(); j++) {
            switch (j % 3) {
                case 0:
                    colour[0] = 'R';
                    break;
                case 1:
                    colour[1] = 'G';
                    break;
                case 2:
                    colour[2] = 'B';
                    break;
            }

            switch (j % 3) {
                case 0:
                    shape[0] = '☻';
                    break;
                case 1:
                    shape[1] = '☼';
                    break;
                case 2:
                    shape[2] = '☯';
                    break;
            }

            switch (j % 3) {
                case 0:
                    animal[0] = 'L';
                    break;
                case 1:
                    animal[1] = 'I';
                    break;
                case 2:
                    animal[2] = 'O';
                    break;
            }
        }

        printf("\n");
    }

    return 0;
}