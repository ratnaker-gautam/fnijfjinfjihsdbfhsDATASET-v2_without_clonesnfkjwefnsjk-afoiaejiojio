//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: authentic
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<string.h>

#define MAX_THEORIES 100

typedef struct {
    char name[50];
    char description[200];
} Theory;

Theory theories[MAX_THEORIES];
int num_theories = 0;

void generate_theory(void) {
    int i, j, k;
    char buf[100];
    Theory *t;

    t = &theories[num_theories];
    strcpy(t->name, "The ");
    strcat(t->name, buf);
    strcat(t->name, " Conspiracy");

    strcpy(buf, "");
    for (i = 0; i < 6; i++) {
        do {
            k = rand() % 26;
        } while (k < 0 || k > 25);
        buf[i] = 'a' + k;
    }

    strcpy(t->description, "In the year ");
    strcat(t->description, buf);
    strcat(t->description, ", a group of ");
    strcat(t->description, buf);
    strcat(t->description, " came together to ");
    strcat(t->description, buf);
    strcat(t->description, " the world. Their plan was to ");
    strcat(t->description, buf);
    strcat(t->description, " by ");
    strcat(t->description, buf);
    strcat(t->description, " the ");
    strcat(t->description, buf);
    strcat(t->description, " and ");
    strcat(t->description, buf);
    strcat(t->description, " the ");
    strcat(t->description, buf);
    strcat(t->description, ". They believed that by doing so, they could ");
    strcat(t->description, buf);
    strcat(t->description, " and ");
    strcat(t->description, buf);
    strcat(t->description, " the ");
    strcat(t->description, buf);
    strcat(t->description, " and ");
    strcat(t->description, buf);
    strcat(t->description, " the ");
    strcat(t->description, buf);
    strcat(t->description, ".");

    num_theories++;
}

int main(void) {
    int i;

    srand(time(NULL));

    for (i = 0; i < num_theories; i++) {
        printf("%s: %s\n", theories[i].name, theories[i].description);
    }

    return 0;
}