//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>
#include <string.h>

#define MAX_NUM_FORTUNES 100
#define MAX_LINE_LENGTH 80

typedef struct {
    char *text;
    int length;
} Fortune;

Fortune fortunes[MAX_NUM_FORTUNES];
int num_fortunes = 0;

void read_fortunes(char *filename) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    int i;

    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: could not open %s\n", filename);
        exit(1);
    }

    i = 0;
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        if (i >= MAX_NUM_FORTUNES) {
            printf("Error: too many fortunes in %s\n", filename);
            exit(1);
        }
        fortunes[i].text = strdup(line);
        fortunes[i].length = strlen(line);
        i++;
    }

    fclose(file);
    num_fortunes = i;
}

void tell_fortune() {
    int i;

    srand(time(NULL));
    i = rand() % num_fortunes;

    printf("%s\n", fortunes[i].text);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    read_fortunes(argv[1]);
    tell_fortune();

    return 0;
}