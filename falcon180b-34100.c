//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 1000

struct word {
    char *name;
    char *description;
};

struct word words[MAX_WORDS];

int main() {
    int i, j, k;
    char *filename = "words.txt";
    FILE *file;
    char line[100];

    // Load words from file
    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error loading words file\n");
        return 1;
    }

    i = 0;
    while (fgets(line, 100, file)!= NULL) {
        words[i].name = strdup(line);
        i++;
    }

    fclose(file);

    // Generate conspiracy theory
    srand(time(NULL));
    k = rand() % i;
    printf("Conspiracy Theory: %s\n", words[k].name);

    // Provide more details about the conspiracy theory
    j = rand() % 3;
    switch (j) {
        case 0:
            printf("The government is hiding the truth about %s.\n", words[k].name);
            break;
        case 1:
            printf("The media is controlled by %s and is spreading lies.\n", words[k].name);
            break;
        case 2:
            printf("The %s are secretly ruling the world.\n", words[k].name);
            break;
    }

    return 0;
}