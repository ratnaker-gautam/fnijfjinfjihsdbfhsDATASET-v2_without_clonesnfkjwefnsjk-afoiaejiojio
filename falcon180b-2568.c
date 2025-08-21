//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// Define the structure of a gene
typedef struct {
    char name[20];
    int length;
    char sequence[100];
} Gene;

// Define the structure of a chromosome
typedef struct {
    char name[20];
    int length;
    Gene genes[100];
} Chromosome;

// Define the structure of a genome
typedef struct {
    char name[20];
    int length;
    Chromosome chromosomes[20];
} Genome;

// Function to generate a random string
void generateRandomString(char* str, int length) {
    for (int i = 0; i < length; i++) {
        str[i] = 'A' + rand() % 26;
    }
    str[length] = '\0';
}

// Function to print a gene
void printGene(Gene gene) {
    printf("Name: %s\n", gene.name);
    printf("Length: %d\n", gene.length);
    printf("Sequence: %s\n\n", gene.sequence);
}

// Function to print a chromosome
void printChromosome(Chromosome chromosome) {
    printf("Name: %s\n", chromosome.name);
    printf("Length: %d\n", chromosome.length);
    printf("Genes:\n");
    for (int i = 0; i < chromosome.length; i++) {
        printGene(chromosome.genes[i]);
    }
}

// Function to print a genome
void printGenome(Genome genome) {
    printf("Name: %s\n", genome.name);
    printf("Length: %d\n", genome.length);
    printf("Chromosomes:\n");
    for (int i = 0; i < genome.length; i++) {
        printChromosome(genome.chromosomes[i]);
    }
}

// Function to generate a random genome
void generateRandomGenome(Genome* genome) {
    srand(time(NULL));
    for (int i = 0; i < genome->length; i++) {
        generateRandomString(genome->chromosomes[i].name, 20);
        genome->chromosomes[i].length = rand() % 100 + 1;
        for (int j = 0; j < genome->chromosomes[i].length; j++) {
            generateRandomString(genome->chromosomes[i].genes[j].name, 20);
            genome->chromosomes[i].genes[j].length = rand() % 1000 + 1;
            generateRandomString(genome->chromosomes[i].genes[j].sequence, genome->chromosomes[i].genes[j].length);
        }
    }
}

int main() {
    Genome genome;
    generateRandomGenome(&genome);
    printGenome(genome);
    return 0;
}