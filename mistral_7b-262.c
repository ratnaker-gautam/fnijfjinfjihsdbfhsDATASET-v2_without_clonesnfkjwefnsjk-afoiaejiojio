//MISTRAL-7B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define THEORIES_COUNT 10
#define WORDS_COUNT 10

const char *theories[THEORIES_COUNT] = {
    "The moon landing was faked.",
    "The U.S. government is hiding extraterrestrial life.",
    "The fluoride in water is a mind control agent.",
    "The 9/11 attacks were an inside job.",
    "The Illuminati is controlling world events.",
    "The New World Order is planning a global takeover.",
    "The CIA invented crack cocaine.",
    "Elvis Presley is still alive.",
    "The pyramids were built by aliens.",
    "The government is using chemtrails to control the weather."
};

const char *words[WORDS_COUNT] = {
    "illuminati",
    "government",
    "aliens",
    "mind control",
    "conspiracy",
    "moon landing",
    "9/11",
    "new world order",
    "chemtrails",
    "fluoride"
};

void generate_theory(void) {
    int i, j;
    char theory[100];

    srand(time(NULL));

    strcpy(theory, theories[rand() % THEORIES_COUNT]);

    for (i = 0; i < 3; i++) {
        j = rand() % WORDS_COUNT;
        strcat(theory, " ");
        strcat(theory, words[j]);
    }

    printf("%s\n", theory);
}

int main() {
    int i;

    srand(time(NULL));

    for (i = 0; i < 10; i++) {
        generate_theory();
    }

    return 0;
}