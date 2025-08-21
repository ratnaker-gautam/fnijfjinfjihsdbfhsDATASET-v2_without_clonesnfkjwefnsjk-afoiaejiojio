//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 100

struct fortune {
    char text[80];
    int length;
};

void generate_fortunes() {
    FILE *fortunes_file = fopen("fortunes.txt", "w");
    if (fortunes_file == NULL) {
        printf("Error: Could not create fortunes file.\n");
        exit(1);
    }

    srand(time(NULL));

    int num_fortunes = rand() % MAX_FORTUNES + 1;
    for (int i = 0; i < num_fortunes; i++) {
        char fortune_text[80];
        sprintf(fortune_text, "Your future holds %s.", rand() % 2? "great success" : "unexpected challenges");
        struct fortune fortune = {.text = fortune_text,.length = strlen(fortune_text) };
        fwrite(&fortune, sizeof(fortune), 1, fortunes_file);
    }

    fclose(fortunes_file);
}

void tell_fortune() {
    FILE *fortunes_file = fopen("fortunes.txt", "r");
    if (fortunes_file == NULL) {
        printf("Error: Could not open fortunes file.\n");
        exit(1);
    }

    struct fortune fortune;
    fread(&fortune, sizeof(fortune), 1, fortunes_file);
    printf("%s\n", fortune.text);

    fclose(fortunes_file);
}

int main() {
    generate_fortunes();
    tell_fortune();

    return 0;
}