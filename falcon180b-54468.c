//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 100

struct fortune {
    char text[80];
    int length;
    int id;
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

        fortunes[i].length = strlen(line);
        strncpy(fortunes[i].text, line, sizeof(fortunes[i].text));
        fortunes[i].id = i;

        i++;
    }

    fclose(file);
}

void print_fortune(struct fortune fortune) {
    printf("%s\n", fortune.text);
}

int main() {
    struct fortune fortunes[MAX_FORTUNES];
    int choice;
    time_t now;

    load_fortunes(fortunes);

    srand(time(&now));
    choice = rand() % MAX_FORTUNES;

    print_fortune(fortunes[choice]);

    return 0;
}