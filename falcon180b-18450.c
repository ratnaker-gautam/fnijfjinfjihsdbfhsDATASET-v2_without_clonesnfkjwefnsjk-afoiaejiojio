//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: scientific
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
        printf("Error opening fortunes file.\n");
        exit(1);
    }

    char line[MAX_FORTUNE_LENGTH];
    while (fgets(line, MAX_FORTUNE_LENGTH, file)!= NULL) {
        int len = strlen(line);
        if (len >= MAX_FORTUNE_LENGTH) {
            len = MAX_FORTUNE_LENGTH - 1;
        }
        strncpy(fortunes[i].text, line, len);
        fortunes[i].text[len] = '\0';
        i++;
    }

    fclose(file);
}

void tell_fortune(struct fortune fortunes[NUM_FORTUNES]) {
    int index = rand() % NUM_FORTUNES;
    printf("%s\n", fortunes[index].text);
}

int main() {
    struct fortune fortunes[NUM_FORTUNES];
    generate_fortunes(fortunes);

    while (1) {
        system("clear");
        tell_fortune(fortunes);
        printf("Press enter to get another fortune or type 'quit' to exit.\n");
        char input[MAX_FORTUNE_LENGTH];
        fgets(input, MAX_FORTUNE_LENGTH, stdin);
        if (strcmp(input, "quit") == 0) {
            break;
        }
    }

    return 0;
}