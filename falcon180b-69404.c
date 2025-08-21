//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FORTUNES 50

struct fortune {
    char text[80];
    int length;
};

void generate_fortunes() {
    FILE *fortunes_file = fopen("fortunes.txt", "w");

    if (fortunes_file == NULL) {
        printf("Error: could not create fortunes file.\n");
        exit(1);
    }

    srand(time(NULL));

    for (int i = 0; i < NUM_FORTUNES; i++) {
        struct fortune fortune = {
           .length = rand() % 80 + 1
        };

        printf("Generating fortune %d...\n", i + 1);
        fflush(stdout);

        for (int j = 0; j < fortune.length; j++) {
            char c = rand() % 26 + 'a';
            fortune.text[j] = c;
        }

        fprintf(fortunes_file, "%s\n", fortune.text);
    }

    fclose(fortunes_file);
    printf("Fortunes generated successfully.\n");
}

void tell_fortune() {
    FILE *fortunes_file = fopen("fortunes.txt", "r");

    if (fortunes_file == NULL) {
        printf("Error: could not open fortunes file.\n");
        exit(1);
    }

    struct fortune fortune;
    fscanf(fortunes_file, "%s", fortune.text);
    fclose(fortunes_file);

    printf("Your fortune:\n%s\n", fortune.text);
}

int main() {
    generate_fortunes();
    tell_fortune();

    return 0;
}