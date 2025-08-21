//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define module 1
typedef struct {
    int a;
    int b;
} module1_t;

module1_t module1_create(int a, int b) {
    module1_t m;
    m.a = a;
    m.b = b;
    return m;
}

void module1_print(module1_t m) {
    printf("module1: a=%d, b=%d\n", m.a, m.b);
}

// Define module 2
typedef struct {
    char *s;
    int len;
} module2_t;

module2_t module2_create(const char *s) {
    module2_t m;
    m.s = strdup(s);
    m.len = strlen(s);
    return m;
}

void module2_print(module2_t m) {
    printf("module2: s=\"%s\", len=%d\n", m.s, m.len);
}

// Define main module
int main() {
    // Create instances of the modules
    module1_t m1 = module1_create(1, 2);
    module2_t m2 = module2_create("Hello, world!");

    // Print the module information
    module1_print(m1);
    module2_print(m2);

    // Free the allocated memory
    free(m2.s);

    return 0;
}