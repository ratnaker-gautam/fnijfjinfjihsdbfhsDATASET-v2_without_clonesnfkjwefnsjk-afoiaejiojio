//MISTRAL-7B DATASET v1.0 Category: Data structures visualization ; Style: irregular
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int wibbles[5];
    float *wobbles;
} WibbleWobble;

int main() {
    WibbleWobble *my_ww;
    int i;

    // Allocate memory for a WibbleWobble structure
    my_ww = calloc(1, sizeof(WibbleWobble));
    if (my_ww == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        exit(1);
    }

    // Initialize the integer array with some values
    for (i = 0; i < 5; i++) {
        my_ww->wibbles[i] = i * 2;
    }

    // Assign the float pointer to point to a new float array with size 3, initialized with some values
    my_ww->wobbles = calloc(3, sizeof(float));
    if (my_ww->wobbles == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        free(my_ww);
        exit(1);
    }

    my_ww->wobbles[0] = 3.14;
    my_ww->wobbles[1] = 1.27;
    my_ww->wobbles[2] = 0.0;

    // Irregularly print the contents of the WibbleWobble structure
    printf("wibble-wobble No.1:\n");
    printf("int wibbles: [");
    for (i = 0; i < 5; i++) {
        printf("%d, ", my_ww->wibbles[i]);
    }
    printf("\b] \n");

    printf("float wobbles: [");
    for (i = 0; i < 3; i++) {
        printf("%.2f, ", my_ww->wobbles[i]);
    }
    printf("\b] \n");

    free(my_ww->wobbles);
    free(my_ww);

    return 0;
}