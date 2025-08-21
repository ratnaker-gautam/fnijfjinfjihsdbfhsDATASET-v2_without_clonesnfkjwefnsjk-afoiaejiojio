//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SEQUENCE_LENGTH 1000
#define MAX_READ_LENGTH 100
#define MAX_CONTEXT_LENGTH 20

typedef struct {
    char sequence[MAX_SEQUENCE_LENGTH];
    int length;
    int quality[MAX_SEQUENCE_LENGTH];
} Read;

typedef struct {
    char context[MAX_CONTEXT_LENGTH];
    int position;
    int length;
    int quality;
} Match;

void generateRandomSequence(char* sequence, int length) {
    for (int i = 0; i < length; i++) {
        sequence[i] = 'A' + rand() % 4;
    }
    sequence[length] = '\0';
}

void generateRandomReads(Read* reads, int numReads, int readLength) {
    for (int i = 0; i < numReads; i++) {
        generateRandomSequence(reads[i].sequence, readLength);
        for (int j = 0; j < reads[i].length; j++) {
            reads[i].quality[j] = rand() % 41;
        }
    }
}

void generateRandomMatches(Match* matches, int numMatches) {
    for (int i = 0; i < numMatches; i++) {
        matches[i].context[0] = 'A' + rand() % 4;
        matches[i].position = rand() % MAX_SEQUENCE_LENGTH;
        matches[i].length = rand() % MAX_READ_LENGTH;
        matches[i].quality = rand() % 41;
    }
}

int main() {
    srand(time(NULL));

    Read reads[10];
    Match matches[20];

    generateRandomReads(reads, 10, 100);
    generateRandomMatches(matches, 20);

    for (int i = 0; i < 10; i++) {
        printf("Read %d: %s\n", i, reads[i].sequence);
    }

    for (int i = 0; i < 20; i++) {
        printf("Match %d: context=%s, position=%d, length=%d, quality=%d\n", i, matches[i].context, matches[i].position, matches[i].length, matches[i].quality);
    }

    return 0;
}