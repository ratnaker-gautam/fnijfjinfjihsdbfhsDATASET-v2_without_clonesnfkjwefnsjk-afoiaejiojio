//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SEQUENCE_LENGTH 100
#define MAX_SAMPLES 10

typedef struct {
    char id[10];
    char sequence[SEQUENCE_LENGTH + 1];
} GenomeSample;

void generate_random_sequence(char *sequence, int length) {
    const char *nucleotides = "ACGT";
    for (int i = 0; i < length; ++i) {
        sequence[i] = nucleotides[rand() % 4];
    }
    sequence[length] = '\0';  // Null-terminate the string
}

void generate_samples(GenomeSample *samples, int num_samples) {
    for (int i = 0; i < num_samples; ++i) {
        snprintf(samples[i].id, sizeof(samples[i].id), "Sample%d", i + 1);
        generate_random_sequence(samples[i].sequence, SEQUENCE_LENGTH);
    }
}

void print_samples(GenomeSample *samples, int num_samples) {
    printf("Generated Genome Samples:\n");
    for (int i = 0; i < num_samples; ++i) {
        printf("%s: %s\n", samples[i].id, samples[i].sequence);
    }
}

double calculate_gc_content(const char *sequence) {
    int gc_count = 0;
    int total_count = strlen(sequence);

    for (int i = 0; i < total_count; ++i) {
        if (sequence[i] == 'G' || sequence[i] == 'C') {
            gc_count++;
        }
    }
    return (double)gc_count / total_count * 100;  // Return percentage
}

void analyze_samples(GenomeSample *samples, int num_samples) {
    printf("\nGC Content Analysis:\n");
    for (int i = 0; i < num_samples; ++i) {
        double gc_content = calculate_gc_content(samples[i].sequence);
        printf("%s: %.2f%% GC content\n", samples[i].id, gc_content);
    }
}

int compare_gc_content(const void *a, const void *b) {
    const GenomeSample *sampleA = (const GenomeSample *)a;
    const GenomeSample *sampleB = (const GenomeSample *)b;
    double gcA = calculate_gc_content(sampleA->sequence);
    double gcB = calculate_gc_content(sampleB->sequence);
    
    if (gcA < gcB) return -1;
    if (gcA > gcB) return 1;
    return 0;
}

void sort_samples_by_gc_content(GenomeSample *samples, int num_samples) {
    qsort(samples, num_samples, sizeof(GenomeSample), compare_gc_content);
}

int main() {
    srand(time(NULL)); // Seed random number generator
    GenomeSample samples[MAX_SAMPLES];

    // Generate random genome samples
    generate_samples(samples, MAX_SAMPLES);

    // Print the generated samples
    print_samples(samples, MAX_SAMPLES);
    
    // Analyze GC content
    analyze_samples(samples, MAX_SAMPLES);

    // Sort samples by GC content
    sort_samples_by_gc_content(samples, MAX_SAMPLES);

    // Print sorted samples
    printf("\nSamples sorted by GC content:\n");
    print_samples(samples, MAX_SAMPLES);
    
    return 0;
}