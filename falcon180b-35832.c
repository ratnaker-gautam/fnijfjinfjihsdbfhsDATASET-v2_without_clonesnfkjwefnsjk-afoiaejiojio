//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 100
#define MAX_FORTUNE_LENGTH 100

struct fortune {
    char text[MAX_FORTUNE_LENGTH];
};

void generate_fortunes() {
    FILE *fortunes_file = fopen("fortunes.txt", "w");
    if (fortunes_file == NULL) {
        fprintf(stderr, "Error: Could not create fortunes file.\n");
        exit(EXIT_FAILURE);
    }

    srand(time(NULL));
    for (int i = 0; i < MAX_FORTUNES; i++) {
        struct fortune fortune = { 0 };
        fortune.text[0] = '\0';
        int length = rand() % MAX_FORTUNE_LENGTH + 1;
        for (int j = 0; j < length; j++) {
            char c = rand() % 26 + 'a';
            if (j == 0 || (j > 0 && rand() % 2 == 0)) {
                c = toupper(c);
            }
            sprintf(&fortune.text[j], "%c", c);
        }
        fprintf(fortunes_file, "%s\n", fortune.text);
    }

    fclose(fortunes_file);
}

int main() {
    generate_fortunes();

    struct fortune fortune = { 0 };
    FILE *fortunes_file = fopen("fortunes.txt", "r");
    if (fortunes_file == NULL) {
        fprintf(stderr, "Error: Could not open fortunes file.\n");
        exit(EXIT_FAILURE);
    }

    fseek(fortunes_file, rand() % MAX_FORTUNES, SEEK_SET);
    fscanf(fortunes_file, "%s", fortune.text);
    fclose(fortunes_file);

    printf("Your fortune is:\n%s\n", fortune.text);

    return 0;
}