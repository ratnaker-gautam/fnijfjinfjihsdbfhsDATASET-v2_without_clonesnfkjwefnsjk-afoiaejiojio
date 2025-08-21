//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 50

struct fortune {
    char text[80];
    char category[20];
};

void load_fortunes(struct fortune fortunes[]) {
    FILE *fp;
    char line[100];
    int i = 0;

    fp = fopen("fortunes.txt", "r");
    if (fp == NULL) {
        printf("Error: Could not open fortunes file.\n");
        exit(1);
    }

    while (fgets(line, 100, fp)!= NULL) {
        if (i >= MAX_FORTUNES) {
            printf("Error: Too many fortunes in file.\n");
            exit(1);
        }
        strcpy(fortunes[i].text, line);
        strcpy(fortunes[i].category, "");
        i++;
    }

    fclose(fp);
}

void get_random_fortune(struct fortune fortunes[], char category[]) {
    int i;
    char *p;

    srand(time(NULL));
    i = rand() % MAX_FORTUNES;

    while (fortunes[i].category[0] == '\0' || strcmp(fortunes[i].category, category)!= 0) {
        i = (i + 1) % MAX_FORTUNES;
    }

    printf("%s\n", fortunes[i].text);
}

int main() {
    struct fortune fortunes[MAX_FORTUNES];
    char category[20];

    load_fortunes(fortunes);

    while (1) {
        printf("Enter a category (or leave blank for any): ");
        scanf("%s", category);

        if (category[0] == '\0') {
            get_random_fortune(fortunes, "");
        } else {
            get_random_fortune(fortunes, category);
        }

        printf("\nPress ENTER to get another fortune...\n");
        getchar();
    }

    return 0;
}