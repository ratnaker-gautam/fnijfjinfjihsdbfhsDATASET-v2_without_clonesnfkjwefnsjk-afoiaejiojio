//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 100

struct fortune {
    char text[80];
};

void load_fortunes(struct fortune fortunes[]) {
    FILE *fp;
    char line[80];
    int count = 0;

    fp = fopen("fortunes.txt", "r");
    if (fp == NULL) {
        printf("Error: Could not open fortunes file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (count >= MAX_FORTUNES) {
            printf("Warning: Reached maximum number of fortunes.\n");
            break;
        }
        strcpy(fortunes[count].text, line);
        count++;
    }

    fclose(fp);
}

void tell_fortune(struct fortune fortunes[]) {
    int index;

    srand(time(NULL));
    index = rand() % MAX_FORTUNES;

    printf("Your fortune is:\n%s\n", fortunes[index].text);
}

int main() {
    struct fortune fortunes[MAX_FORTUNES];

    load_fortunes(fortunes);

    while (1) {
        printf("Press 'q' to quit or any other key to tell your fortune.\n");
        char choice;
        scanf("%c", &choice);

        if (choice == 'q' || choice == 'Q') {
            break;
        }

        tell_fortune(fortunes);
    }

    return 0;
}