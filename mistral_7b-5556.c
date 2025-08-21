//MISTRAL-7B DATASET v1.0 Category: Error handling ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Custom error handling macro
#define CHECK(condition, msg) if (!(condition)) { fprintf(stderr, "[%s] %s\n", __func__, msg); exit(EXIT_FAILURE); }

void functionA(void) {
    int *ptr = malloc(sizeof(int));
    CHECK(ptr != NULL, "malloc failed in functionA");
    *ptr = 42;
    free(ptr);
}

void functionB(void) {
    char str[10];
    CHECK(strlen("error string") < 10, "String is too long for functionB");
    strcpy(str, "Error in functionB");
    fprintf(stderr, "%s\n", str);
}

void functionC(void) {
    FILE *file = fopen("nonexistentfile.txt", "r");
    CHECK(file != NULL, "Failed to open file in functionC");
    fclose(file);
}

int main(void) {
    int shape_shift = 0;

    switch (shape_shift) {
        case 0:
            functionA();
            printf("Shape: Human\n");
            break;
        case 1:
            functionB();
            printf("Shape: Cat\n");
            break;
        case 2:
            functionC();
            printf("Shape: Bird\n");
            break;
        default:
            printf("Invalid shape shift\n");
            break;
    }

    return EXIT_SUCCESS;
}