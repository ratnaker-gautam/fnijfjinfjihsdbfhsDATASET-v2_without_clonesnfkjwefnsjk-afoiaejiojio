//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SEQUENCE_LENGTH 10000
#define MAX_ALLELES 5
#define MAX_SNPS 1000

typedef struct {
    char allele;
    int frequency;
} Allele;

typedef struct {
    char name;
    int position;
} SNP;

typedef struct {
    char name;
    int length;
    Allele alleles[MAX_ALLELES];
} Sequence;

Sequence generateRandomSequence(int length) {
    Sequence sequence;
    srand(time(NULL));
    sequence.name = 'A';
    sequence.length = length;
    for (int i = 0; i < MAX_ALLELES; i++) {
        sequence.alleles[i].allele = 'A' + rand() % 4;
        sequence.alleles[i].frequency = rand() % 100;
    }
    return sequence;
}

void printSequence(Sequence sequence) {
    printf("Sequence Name: %c\n", sequence.name);
    printf("Sequence Length: %d\n", sequence.length);
    printf("Alleles:\n");
    for (int i = 0; i < MAX_ALLELES; i++) {
        printf("  %c: %d%%\n", sequence.alleles[i].allele, sequence.alleles[i].frequency);
    }
}

void printSNP(SNP snp) {
    printf("SNP Name: %c\n", snp.name);
    printf("SNP Position: %d\n", snp.position);
}

int main() {
    Sequence sequence1 = generateRandomSequence(MAX_SEQUENCE_LENGTH);
    Sequence sequence2 = generateRandomSequence(MAX_SEQUENCE_LENGTH);
    SNP snp1, snp2;
    int position = 0;
    while (position < MAX_SNPS) {
        snp1.name = 'A' + rand() % 26;
        snp1.position = rand() % MAX_SEQUENCE_LENGTH;
        snp2.name = 'A' + rand() % 26;
        snp2.position = rand() % MAX_SEQUENCE_LENGTH;
        if (snp1.position!= snp2.position) {
            printf("SNP Comparison:\n");
            printSNP(snp1);
            printSNP(snp2);
            int matchCount = 0;
            for (int i = 0; i < MAX_ALLELES; i++) {
                if (sequence1.alleles[i].allele == sequence2.alleles[i].allele) {
                    matchCount++;
                }
            }
            printf("Match Count: %d\n", matchCount);
            position++;
        }
    }
    return 0;
}