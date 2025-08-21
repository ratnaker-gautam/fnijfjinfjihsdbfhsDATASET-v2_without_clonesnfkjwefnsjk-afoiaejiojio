//MISTRAL-7B DATASET v1.0 Category: Fractal Generation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>
#include <stdint.h>
#include <stdbool.h>

typedef struct { double x, y; } point;
typedef struct { point p; int recur; } command;

void sierpinski(point c, double len, int depth) {
    command commands[8];
    int i, idx = 0;

    if (depth > 0) {
        commands[idx++] = (command){{c.x + len / 3, c.y}, 1};
        commands[idx++] = (command){{c.x + 2 * len / 3, c.y}, 1};
        commands[idx++] = (command){{c.x + len / 3, c.y + len / sqrt(3)}, 1};
        commands[idx++] = (command){{c.x + len / 3, c.y - len / sqrt(3)}, 1};

        for (i = 0; i < idx; i++)
            sierpinski(commands[i].p, len / 3, depth - 1);
    }

    if (commands[idx - 1].recur)
        printf("F %f %f %f\n", commands[idx - 1].p.x, commands[idx - 1].p.y, 0);
}

int main(void) {
    point origin = {0, 0};
    double side_length = 1024;
    int depth = 10;

    printf("MetaPost\n");
    printf("procedures:\n");
    printf("  sierpinski {\n");
    printf("    save\n");
    printf("    translate %f %f\n", origin.x, origin.y);
    printf("    sierpinskiTriangle\n");
    printf("  } def\n");
    printf("  sierpinskiTriangle {\n");
    printf("    %% Initialize variables for recursive calls.\n");
    printf("    /len exch def\n");
    printf("    /depth exch def\n");
    printf("    /c currentpoint def\n");
    printf("    /len3 len 3 mul def\n");
    printf("    /sqrt3 len2 9 mul 2 div def\n");
    printf("    %% Recursively generate the triangle.\n");
    printf("    sierpinski c len depth\n");
    printf("    sierpinski [ c [ c 2  roll ] 2 index add ] 3 -1 roll\n");
    printf("    sierpinski [ c [ c 2  roll ] 2 index add ] 3 -1 roll\n");
    printf("    sierpinski [ c [ c 2  roll ] 2 index add ] 3 -1 roll\n");
    printf("    restore\n");
    printf("  } def\n");
    printf("end\n");

    sierpinski(origin, side_length, depth);
    printf("show\n");

    return EXIT_SUCCESS;
}