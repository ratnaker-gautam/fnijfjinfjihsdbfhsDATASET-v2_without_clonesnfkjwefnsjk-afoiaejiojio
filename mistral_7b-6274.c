//MISTRAL-7B DATASET v1.0 Category: Automated Fortune Teller ; Style: Cryptic
#define _CRYPTIC_FORTUNE_TELLER_
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ECHO(x) printf("%s\n", #x)
#define PRINT_RANDOM(x) printf("%s: %d\n", #x, rand() % 3)

typedef struct _fortune {
    char *question;
    char *answer[3];
} fortune;

fortune fortunes[] = {
    {
        "What lies beneath the veil of the moon?",
        {"Secrets.", "Lies.", "Truth."}
    },
    {
        "What whispers to thee in the dead of night?",
        {"Fate's call.", "The wind.", "Your heart."}
    },
    {
        "Which path leads to enlightenment?",
        {"The path of the righteous.", "The path of darkness.", "The path of confusion."}
    },
    {
        "What lies in the heart of the serpent?",
        {"Wisdom.", "Poison.", "Power."}
    },
    {
        "What is the key to unlock the secrets of the universe?",
        {"Love.", "Knowledge.", "Power."}
    },
};

void tellFortune(fortune *f) {
    int index = rand() % 3;
    printf("%s\n", f->question);
    printf("%s\n", f->answer[index]);
}

int main() {
    srand(time(NULL));
    int i;

    for (i = 0; i < 5; i++) {
        fortune *f = fortunes + rand() % (sizeof(fortunes) / sizeof(fortune));
        tellFortune(f);
    }

    return 0;
}