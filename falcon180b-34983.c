//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: beginner-friendly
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
        printf("Error creating fortunes file.\n");
        exit(1);
    }

    srand(time(NULL));
    for (int i = 0; i < MAX_FORTUNES; i++) {
        struct fortune fortune = { 0 };
        fortune.text[0] = '\0';

        int length = rand() % MAX_FORTUNE_LENGTH + 1;
        for (int j = 0; j < length; j++) {
            char c = rand() % 26 + 'a';
            if (c >= 'a' && c <= 'z') {
                fortune.text[j] = c;
            }
        }

        fprintf(fortunes_file, "%s\n", fortune.text);
    }

    fclose(fortunes_file);
}

void tell_fortune() {
    FILE *fortunes_file = fopen("fortunes.txt", "r");
    if (fortunes_file == NULL) {
        printf("Error opening fortunes file.\n");
        exit(1);
    }

    char fortune_text[MAX_FORTUNE_LENGTH] = { 0 };
    fgets(fortune_text, MAX_FORTUNE_LENGTH, fortunes_file);
    fclose(fortunes_file);

    printf("Your fortune: %s\n", fortune_text);
}

int main() {
    generate_fortunes();
    tell_fortune();

    return 0;
}