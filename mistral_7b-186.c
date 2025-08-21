//MISTRAL-7B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct base {
 char letter;
 int probability;
} base_t;

base_t bases[4] = {
 {'A', 30}, {'C', 20}, {'G', 25}, {'T', 25}
};

void roll_dice(void) {
 int i, roll;

 roll = rand() % 100;
 for (i = 0; i < 4; i++) {
 if (roll < bases[i].probability) {
 printf("%c", bases[i].letter);
 break;
 }
 roll -= bases[i].probability;
 }
}

void read_dna_fragment(void) {
 int i, length = 10;
 char dna[length + 1];

 for (i = 0; i <= length; i++)
 dna[i] = '\0';

 printf("Sequencing fragment of length %d:\n", length);

 for (i = 0; i < length; i++) {
 roll_dice();
 dna[i] = bases[i % 4].letter;
 }

 dna[length] = '\0';
 printf("Sequenced fragment: %s\n", dna);
}

int main(void) {
 int i;

 srand(time(NULL));

 for (i = 0; i < 5; i++) {
 read_dna_fragment();
 printf("\n");
 }

 return 0;
}