//MISTRAL-7B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/mman.h>
#include <fcntl.h>
#include <sys/stat.h>

#define SEQ_LEN 1000000
#define CHUNK_SIZE (1024 * 1024)
#define ALPHABET_SIZE 4
#define MEM_ALLOC_SIZE (SEQ_LEN * ALPHABET_SIZE)
#define FILE_NAME "genome.txt"

typedef struct {
    char *seq;
    size_t length;
} sequence_t;

sequence_t *read_sequence_file(const char *filename);
void print_sequence(sequence_t *seq);
sequence_t *create_sequence(size_t length);
void simulate_genome_sequencing(sequence_t *ref_seq, size_t read_len, FILE *output_file);

int main(int argc, char **argv) {
    sequence_t *ref_seq = read_sequence_file(FILE_NAME);
    FILE *output_file = fopen("sequencing_results.txt", "w");
    simulate_genome_sequencing(ref_seq, SEQ_LEN / 100, output_file);
    free(ref_seq->seq);
    free(ref_seq);
    fclose(output_file);
    return 0;
}

sequence_t *read_sequence_file(const char *filename) {
    int fd = open(filename, O_RDONLY);
    if (fd < 0) {
        perror("Could not open file");
        exit(EXIT_FAILURE);
    }

    struct stat file_stat;
    fstat(fd, &file_stat);

    char *seq_data = mmap(NULL, file_stat.st_size, PROT_READ, MAP_PRIVATE, fd, 0);
    if (seq_data == MAP_FAILED) {
        perror("Could not map file to memory");
        exit(EXIT_FAILURE);
    }

    size_t length = file_stat.st_size;
    sequence_t *seq = create_sequence(length);
    memcpy(seq->seq, seq_data, length);
    seq->length = length;

    munmap(seq_data, file_stat.st_size);
    close(fd);

    return seq;
}

void print_sequence(sequence_t *seq) {
    printf("Sequence: %s\n", seq->seq);
    printf("Length: %lu\n", seq->length);
}

sequence_t *create_sequence(size_t length) {
    sequence_t *seq = mmap(NULL, sizeof(sequence_t), PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON, -1, 0);
    if (seq == MAP_FAILED) {
        perror("Could not allocate memory for sequence structure");
        exit(EXIT_FAILURE);
    }

    seq->seq = mmap(NULL, length * ALPHABET_SIZE, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON, -1, 0);
    if (seq->seq == MAP_FAILED) {
        perror("Could not allocate memory for sequence data");
        exit(EXIT_FAILURE);
    }

    seq->length = length;
    return seq;
}

void simulate_genome_sequencing(sequence_t *ref_seq, size_t read_len, FILE *output_file) {
    printf("Simulating genome sequencing...\n");
    for (size_t start_pos = 0; start_pos < ref_seq->length - read_len; start_pos += read_len) {
        size_t chunk_size = read_len < CHUNK_SIZE ? read_len : CHUNK_SIZE;
        char *chunk = mmap(NULL, chunk_size, PROT_READ, MAP_PRIVATE | MAP_ANON, -1, 0);
        if (chunk == MAP_FAILED) {
            perror("Could not allocate memory for sequencing chunk");
            exit(EXIT_FAILURE);
        }

        memcpy(chunk, ref_seq->seq + start_pos, chunk_size);
        seq_read(chunk, output_file);

        munmap(chunk, chunk_size);
    }
    printf("Genome sequencing completed.\n");
}

void seq_read(char *seq, FILE *output_file) {
    srand(time(NULL));
    for (size_t i = 0; i < strlen(seq); ++i) {
        char base = rand() % ALPHABET_SIZE ? 'A' + rand() % ALPHABET_SIZE : 'N';
        fwrite(&base, sizeof(char), 1, output_file);
    }
}