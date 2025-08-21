//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FORTUNES 100
#define MAX_FORTUNE_LENGTH 80

struct fortune {
    char text[MAX_FORTUNE_LENGTH];
};

void generate_fortunes(struct fortune fortunes[NUM_FORTUNES]) {
    int i;
    for (i = 0; i < NUM_FORTUNES; i++) {
        fortunes[i].text[0] = '\0';
    }

    FILE *file = fopen("fortunes.txt", "r");
    if (file == NULL) {
        printf("Error: could not open fortunes.txt\n");
        exit(1);
    }

    int num_fortunes_read = 0;
    while (fgets(fortunes[num_fortunes_read].text, MAX_FORTUNE_LENGTH, file)!= NULL) {
        num_fortunes_read++;
        if (num_fortunes_read >= NUM_FORTUNES) {
            break;
        }
    }

    fclose(file);
}

void print_fortune(struct fortune fortune) {
    printf("Your fortune: %s\n", fortune.text);
}

int main() {
    struct fortune fortunes[NUM_FORTUNES];

    generate_fortunes(fortunes);

    srand(time(NULL));
    int index = rand() % NUM_FORTUNES;

    print_fortune(fortunes[index]);

    return 0;
}