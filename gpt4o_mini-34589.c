//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SEQUENCES 100
#define SEQUENCE_LENGTH 100
#define ALPHABET "ACGT"

typedef struct {
    char name[50];
    char sequence[SEQUENCE_LENGTH + 1];
} Genome;

void generate_sequence(char *sequence, int len) {
    for (int i = 0; i < len; i++) {
        int random_index = rand() % 4;
        sequence[i] = ALPHABET[random_index];
    }
    sequence[len] = '\0'; // Null-terminate the string
}

void print_genome(const Genome *genome) {
    printf("Name: %s\n", genome->name);
    printf("Sequence: %s\n\n", genome->sequence);
}

void generate_genomes(Genome *genomes, int count) {
    for (int i = 0; i < count; i++) {
        snprintf(genomes[i].name, sizeof(genomes[i].name), "Genome_%d", i + 1);
        generate_sequence(genomes[i].sequence, SEQUENCE_LENGTH);
    }
}

int compare_genome(const void *a, const void *b) {
    const Genome *genome_a = (const Genome *)a;
    const Genome *genome_b = (const Genome *)b;
    return strcmp(genome_a->sequence, genome_b->sequence);
}

void sort_genomes(Genome *genomes, int count) {
    qsort(genomes, count, sizeof(Genome), compare_genome);
}

void save_genomes(const Genome *genomes, int count, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }
    
    for (int i = 0; i < count; i++) {
        fprintf(file, ">%s\n%s\n", genomes[i].name, genomes[i].sequence);
    }
    fclose(file);
}

void load_genomes(Genome *genomes, int *count, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }
    
    char line[SEQUENCE_LENGTH + 50];
    *count = 0;
    
    while (fgets(line, sizeof(line), file)) {
        if (line[0] == '>') {
            if (*count >= MAX_SEQUENCES) {
                fprintf(stderr, "Exceeded maximum number of sequences.\n");
                break;
            }
            sscanf(line + 1, "%s", genomes[*count].name);
            fgets(genomes[*count].sequence, sizeof(genomes[*count].sequence), file);
            genomes[*count].sequence[strcspn(genomes[*count].sequence, "\n")] = '\0'; // Remove newline
            (*count)++;
        }
    }
    fclose(file);
}

void mutate_sequence(char *sequence, float mutation_rate) {
    for (int i = 0; i < SEQUENCE_LENGTH; i++) {
        if ((float)rand() / RAND_MAX < mutation_rate) {
            int random_index = rand() % 4;
            sequence[i] = ALPHABET[random_index];
        }
    }
}

int main() {
    srand(time(NULL));
    
    Genome genomes[MAX_SEQUENCES];
    int genome_count = 10;

    // Generate random genomes
    printf("Generating genomes...\n");
    generate_genomes(genomes, genome_count);
    
    // Print generated genomes
    for (int i = 0; i < genome_count; i++) {
        print_genome(&genomes[i]);
    }

    // Sort genomes
    sort_genomes(genomes, genome_count);
    printf("Sorted genomes:\n");
    for (int i = 0; i < genome_count; i++) {
        print_genome(&genomes[i]);
    }

    // Save to file
    const char *filename = "genomes.txt";
    save_genomes(genomes, genome_count, filename);
    printf("Genomes saved to %s\n", filename);

    // Load genomes
    Genome loaded_genomes[MAX_SEQUENCES];
    int loaded_count;
    load_genomes(loaded_genomes, &loaded_count, filename);
    printf("Loaded genomes from file:\n");
    for (int i = 0; i < loaded_count; i++) {
        print_genome(&loaded_genomes[i]);
    }

    // Mutate sequences
    float mutation_rate = 0.05; // 5% mutation rate
    printf("Mutating loaded genomes...\n");
    for (int i = 0; i < loaded_count; i++) {
        mutate_sequence(loaded_genomes[i].sequence, mutation_rate);
        print_genome(&loaded_genomes[i]);
    }

    return 0;
}