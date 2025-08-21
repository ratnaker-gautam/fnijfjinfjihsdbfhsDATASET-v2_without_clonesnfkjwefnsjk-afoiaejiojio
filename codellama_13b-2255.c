//Code Llama-13B DATASET v1.0 Category: Typing Speed Test ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Typing speed test program

int main() {
    int i, j, k, l, m;
    int n, o, p, q, r;
    int s, t, u, v, w;
    int x, y, z, a, b;

    // Initialize variables
    i = 0;
    j = 0;
    k = 0;
    l = 0;
    m = 0;
    n = 0;
    o = 0;
    p = 0;
    q = 0;
    r = 0;
    s = 0;
    t = 0;
    u = 0;
    v = 0;
    w = 0;
    x = 0;
    y = 0;
    z = 0;
    a = 0;
    b = 0;

    // Generate random string
    char str[256];
    srand(time(NULL));
    for (int i = 0; i < 256; i++) {
        str[i] = rand() % 95 + 32;
    }
    str[255] = '\0';

    // Start timer
    clock_t start = clock();

    // Prompt user to start typing
    printf("Type the following string as fast as you can: ");
    printf("%s\n", str);

    // Read input from user
    char input[256];
    scanf("%s", input);

    // Stop timer
    clock_t end = clock();

    // Calculate time elapsed
    double time_taken = (double)(end - start) / CLOCKS_PER_SEC;

    // Print results
    printf("Time taken: %f seconds\n", time_taken);

    // Check if input is correct
    if (strcmp(input, str) == 0) {
        printf("Correct!\n");
    } else {
        printf("Incorrect.\n");
    }

    return 0;
}