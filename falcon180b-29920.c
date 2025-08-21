//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

enum {
    NUM_FORTUNES = 50
};

struct fortune {
    char text[80];
};

void load_fortunes(struct fortune fortunes[]) {
    FILE *file;
    char line[100];
    int i = 0;

    file = fopen("fortunes.txt", "r");
    if (file == NULL) {
        printf("Error loading fortunes.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        strcpy(fortunes[i].text, line);
        i++;
    }

    fclose(file);
}

void tell_fortune(struct fortune fortunes[]) {
    int index;

    srand(time(NULL));
    index = rand() % NUM_FORTUNES;

    printf("%s\n", fortunes[index].text);
}

int main() {
    struct fortune fortunes[NUM_FORTUNES];

    load_fortunes(fortunes);

    while (1) {
        printf("Press enter for another fortune...\n");
        getchar();
        tell_fortune(fortunes);
    }

    return 0;
}