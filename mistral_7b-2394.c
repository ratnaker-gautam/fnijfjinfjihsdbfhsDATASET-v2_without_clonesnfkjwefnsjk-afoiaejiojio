//MISTRAL-7B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_THEORY_LENGTH 1000
#define NUM_CONSPIRACIES 10
#define NUM_CONSPIRACY_PARTS 5

char *conspiracy_parts[NUM_CONSPIRACY_PARTS] = {
        "reptilian",
        "aliens",
        "Illuminati",
        "global_elite",
        "mind_control"
};

void generate_conspiracy(int depth, char *buffer) {
    int i, len;

    if (depth > 10) {
        printf("%s\n", buffer);
        exit(0);
    }

    len = snprintf(buffer + strlen(buffer), MAX_THEORY_LENGTH - strlen(buffer),
            "The %s %s that %s %s %s!\n",
            conspiracy_parts[rand() % NUM_CONSPIRACIES],
            conspiracy_parts[rand() % NUM_CONSPIRACIES],
            conspiracy_parts[rand() % NUM_CONSPIRACIES],
            conspiracy_parts[rand() % NUM_CONSPIRACIES],
            conspiracy_parts[rand() % NUM_CONSPIRACIES]);

    for (i = 0; i < depth; i++) {
        generate_conspiracy(depth + 1, buffer);
    }
}

int main() {
    char theory[MAX_THEORY_LENGTH];

    srand(time(NULL));

    generate_conspiracy(0, theory);

    return 0;
}