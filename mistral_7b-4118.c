//MISTRAL-7B DATASET v1.0 Category: Antivirus scanner ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_FILE_SIZE (1ULL << 30) // 32 MB
#define BUFFER_SIZE 4096
#define ALPHABET_SIZE 256

typedef struct FileStat {
    char name[256];
    unsigned char *data;
    size_t size;
    double entropy;
} FileStat;

void calculate_entropy(const unsigned char *data, size_t length, double *entropy) {
    int counts[ALPHABET_SIZE] = { 0 };
    size_t i, total = 0;

    for (i = 0; i < length; ++i) {
        ++counts[(unsigned char)data[i]];
        ++total;
    }

    for (i = 0; i < ALPHABET_SIZE; ++i) {
        double proportion = (double)counts[i] / total;
        *entropy += proportion * log2(proportion);
    }

    *entropy = -*entropy;
}

int main() {
    FILE *file;
    unsigned char buffer[BUFFER_SIZE];
    FileStat file_stat;
    size_t bytes_read, total_bytes = 0;

    if (fgets(file_stat.name, sizeof(file_stat.name), stdin) == NULL) {
        perror("Error reading file name");
        return EXIT_FAILURE;
    }

    file = fopen(file_stat.name, "rb");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    file_stat.data = malloc(MAX_FILE_SIZE);
    if (file_stat.data == NULL) {
        perror("Error allocating memory for file data");
        fclose(file);
        return EXIT_FAILURE;
    }

    while ((bytes_read = fread(buffer, sizeof(unsigned char), BUFFER_SIZE, file)) > 0) {
        total_bytes += bytes_read;
        memcpy(file_stat.data + total_bytes - bytes_read, buffer, bytes_read);

        if (total_bytes >= MAX_FILE_SIZE) {
            perror("File too large");
            free(file_stat.data);
            fclose(file);
            return EXIT_FAILURE;
        }
    }

    file_stat.size = total_bytes;
    calculate_entropy(file_stat.data, total_bytes, &file_stat.entropy);

    printf("File %s, size: %ld bytes, entropy: %.6f\n", file_stat.name, file_stat.size, file_stat.entropy);

    free(file_stat.data);
    fclose(file);

    return EXIT_SUCCESS;
}