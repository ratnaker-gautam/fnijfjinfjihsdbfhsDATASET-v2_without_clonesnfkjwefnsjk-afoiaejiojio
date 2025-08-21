//MISTRAL-7B DATASET v1.0 Category: Automated Fortune Teller ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_FORTUNES 10
#define FORTUNE_LEN 80

char *fortunes[MAX_FORTUNES];

void generate_fortune(char *fortune) {
    static const char *sources[] = {
        "The ancient scrolls say: ",
        "The mystic oracle foretells: ",
        "The stars align to reveal: ",
        "The cosmic winds whisper: ",
        "The eternal book of secrets says: ",
        "The wise sage once spoke: ",
        "The enchanted crystal ball shows: ",
        "The prophetic dragon predicts: "
    };

    int i;
    strcpy(fortune, sources[rand() % (sizeof(sources) / sizeof(sources[0]))]);
    strcat(fortune, "\n");

    int len = strlen(fortunes[rand() % MAX_FORTUNES]);
    if (len > 0) {
        strcat(fortune, &fortunes[rand() % MAX_FORTUNES][0]);
        strcat(fortune, ",\n");
    }

    int j;
    for (j = 0; j < 3; j++) {
        int k = rand() % 21;
        int m = rand() % 13;
        int n = rand() % 26;
        char c1 = 'A' + m;
        char c2 = 'A' + k;
        char c3 = 'A' + (k + 9 > 'Z' ? k + 9 - 26 : k + 9);

        strcat(fortune, &c1);
        strcat(fortune, &c2);
        strcat(fortune, &c3);
        strcat(fortune, " ");
    }

    strcat(fortune, "will bring you ");

    int fortune_type = rand() % 3;
    switch (fortune_type) {
        case 0:
            strcat(fortune, "good luck.");
            break;
        case 1:
            strcat(fortune, "misfortune.");
            break;
        case 2:
            strcat(fortune, "both good and bad.");
            break;
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < MAX_FORTUNES; i++) {
        fortunes[i] = malloc(FORTUNE_LEN);
    }

    for (int i = 0; i < MAX_FORTUNES; i++) {
        generate_fortune(fortunes[i]);
    }

    int i;
    for (i = 0; i < 3; i++) {
        printf("%s\n", fortunes[i]);
    }

    for (int i = 0; i < MAX_FORTUNES; i++) {
        free(fortunes[i]);
    }

    return 0;
}