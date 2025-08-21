//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define CONSPIRACY_MAX_LENGTH 200
#define CONSPIRACY_MAX_KEYWORDS 30

// Keywords for the conspiracy theory
char *keywords[] = {
    "aliens",
    "government",
    "secret",
    "illuminati",
    "chemtrails",
    "9/11",
    "moon landing",
    "area 51",
    "reptilians",
    "mason",
    "new world order",
    "flat earth",
    "big pharma",
    "deep state",
    "sandy hook",
    "covid-19",
    "vaccines",
    "climate change",
    "faked death",
    "false flag",
    "mind control",
    "mk ultra",
    "nwo",
    "qanon",
    "united nations",
    "zionist"
};

char generate_conspiracy_theory(int length) {
    char theory[CONSPIRACY_MAX_LENGTH];
    memset(theory, 0, CONSPIRACY_MAX_LENGTH);
    int i;

    for (i = 0; i < length; i++) {
        int keyword_index = rand() % CONSPIRACY_MAX_KEYWORDS;
        strncat(theory, keywords[keyword_index], strlen(keywords[keyword_index]));
        if (i < length - 1) {
            strncat(theory, " ", 1);
        }
    }

    return theory;
}

int main() {
    srand(time(NULL));

    int length = rand() % (CONSPIRACY_MAX_LENGTH - 10) + 10;
    char theory[CONSPIRACY_MAX_LENGTH];

    strcpy(theory, "Have you heard about the ");
    strcat(theory, generate_conspiracy_theory(length));
    strcat(theory, "? It's all over the internet.");

    printf("%s\n", theory);

    return 0;
}