//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: multivariable
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<string.h>

#define MAX_SEQUENCE_LENGTH 1000
#define MAX_ALPHABET_SIZE 4
#define MAX_MUTATION_RATE 0.01

typedef struct{
    char sequence[MAX_SEQUENCE_LENGTH];
    int length;
}Genome;

typedef struct{
    char alphabet[MAX_ALPHABET_SIZE];
    int size;
}Alphabet;

void generate_random_genome(Genome* genome, Alphabet* alphabet){
    srand(time(NULL));
    for(int i=0;i<MAX_SEQUENCE_LENGTH;i++){
        genome->sequence[i] = alphabet->alphabet[rand()%alphabet->size];
    }
    genome->length = rand()%(MAX_SEQUENCE_LENGTH-1) + 1;
}

void print_genome(Genome* genome){
    printf("Sequence: %s\n", genome->sequence);
    printf("Length: %d\n", genome->length);
}

void mutate_genome(Genome* genome, Alphabet* alphabet, float mutation_rate){
    for(int i=0;i<genome->length;i++){
        if(rand()%100 < mutation_rate*100){
            int new_index = rand()%alphabet->size;
            genome->sequence[i] = alphabet->alphabet[new_index];
        }
    }
}

int main(){
    Alphabet alphabet;
    alphabet.size = 4;
    alphabet.alphabet[0] = 'A';
    alphabet.alphabet[1] = 'C';
    alphabet.alphabet[2] = 'G';
    alphabet.alphabet[3] = 'T';

    Genome genome;
    generate_random_genome(&genome, &alphabet);
    print_genome(&genome);

    mutate_genome(&genome, &alphabet, MAX_MUTATION_RATE);
    print_genome(&genome);

    return 0;
}