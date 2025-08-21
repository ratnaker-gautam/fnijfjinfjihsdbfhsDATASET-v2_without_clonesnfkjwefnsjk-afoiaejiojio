//GEMINI-pro DATASET v1.0 Category: Memory management ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>

#define EXIT_SUCCESS    0
#define EXIT_FAILURE    1

int main(void) {

    /* START OF INTERESTING CODE */
    unsigned char *p1, *p2;
    size_t size1 = 10, size2 = 20;
    int i;

    /* First allocation */
    p1 = malloc(size1);
    if (p1 == NULL) {
        perror("malloc");
        return EXIT_FAILURE;
    }

    /* Print the content of p1 */
    printf("p1: ");
    for (i = 0; i < size1; i++) {
        printf("%d ", p1[i]);
    }
    printf("\n");

    /* Second allocation */
    p2 = malloc(size2);
    if (p2 == NULL) {
        perror("malloc");
        free(p1); /* Free the first allocation if the second fails */
        return EXIT_FAILURE;
    }

    /* Print the content of p2 */
    printf("p2: ");
    for (i = 0; i < size2; i++) {
        printf("%d ", p2[i]);
    }
    printf("\n");

    /* Reallocation */
    p1 = realloc(p1, size2);
    if (p1 == NULL) {
        perror("realloc");
        free(p2); /* Free the second allocation if the reallocation fails */
        return EXIT_FAILURE;
    }

    /* Print the content of p1 again */
    printf("p1: ");
    for (i = 0; i < size2; i++) {
        printf("%d ", p1[i]);
    }
    printf("\n");

    /* Free the allocations */
    free(p1);
    free(p2);

    return EXIT_SUCCESS; /* END OF INTERESTING CODE */
}