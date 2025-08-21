//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 100
#define MAX_FORTUNE_LENGTH 80

typedef struct {
    char *text;
    int length;
} Fortune;

Fortune fortunes[MAX_FORTUNES];
int numFortunes;

void readFortunes(char *filename) {
    FILE *fp;
    char line[MAX_FORTUNE_LENGTH];
    int i;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error opening fortune file %s\n", filename);
        exit(1);
    }

    i = 0;
    while (fgets(line, MAX_FORTUNE_LENGTH, fp)!= NULL) {
        fortunes[i].text = strdup(line);
        fortunes[i].length = strlen(line);
        i++;
        if (i >= MAX_FORTUNES) {
            break;
        }
    }
    numFortunes = i;

    fclose(fp);
}

void tellFortune() {
    int index;

    srand(time(NULL));
    index = rand() % numFortunes;

    printf("Your fortune is:\n");
    printf("%s\n", fortunes[index].text);
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <fortune_file>\n", argv[0]);
        exit(1);
    }

    readFortunes(argv[1]);

    while (1) {
        tellFortune();
    }

    return 0;
}