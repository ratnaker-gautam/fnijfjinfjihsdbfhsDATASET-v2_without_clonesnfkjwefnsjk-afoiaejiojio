//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 100

struct fortune {
    char text[80];
    int length;
};

void load_fortunes(struct fortune fortunes[]) {
    FILE *file;
    char line[80];
    int i = 0;

    file = fopen("fortunes.txt", "r");
    if (file == NULL) {
        printf("Error: could not open fortunes file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        if (i >= MAX_FORTUNES) {
            printf("Warning: reached maximum number of fortunes.\n");
            break;
        }

        strcpy(fortunes[i].text, line);
        fortunes[i].length = strlen(line);
        i++;
    }

    fclose(file);
}

void tell_fortune(struct fortune fortunes[], int num_fortunes) {
    srand(time(NULL));
    int choice = rand() % num_fortunes;

    printf("Your fortune: %s\n", fortunes[choice].text);
}

int main() {
    struct fortune fortunes[MAX_FORTUNES];

    load_fortunes(fortunes);
    tell_fortune(fortunes, sizeof(fortunes) / sizeof(fortunes[0]));

    return 0;
}