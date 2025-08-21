//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_FORTUNES 100
#define MAX_FORTUNE_LENGTH 100

struct fortune {
    char text[MAX_FORTUNE_LENGTH];
    int length;
};

struct fortune fortunes[MAX_FORTUNES];
int num_fortunes;

void read_fortunes(char *filename) {
    FILE *fp;
    char line[MAX_FORTUNE_LENGTH];
    int i;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: could not open %s\n", filename);
        exit(1);
    }

    i = 0;
    while (fgets(line, MAX_FORTUNE_LENGTH, fp)!= NULL && i < MAX_FORTUNES) {
        fortunes[i].length = strlen(line);
        strcpy(fortunes[i].text, line);
        i++;
    }

    fclose(fp);
    num_fortunes = i;
}

void tell_fortune() {
    int index;

    srand(time(NULL));
    index = rand() % num_fortunes;

    printf("Your fortune: %s\n", fortunes[index].text);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <fortunes_file>\n", argv[0]);
        return 1;
    }

    read_fortunes(argv[1]);
    tell_fortune();

    return 0;
}