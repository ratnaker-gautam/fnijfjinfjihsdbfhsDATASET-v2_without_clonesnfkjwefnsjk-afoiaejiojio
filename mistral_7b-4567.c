//MISTRAL-7B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#define TABLE_SIZE 1000003
#define K 10

typedef struct {
    char seq[K + 1];
    int count;
} HashNode;

unsigned long long hash(char *seq) {
    unsigned long long hash = 0;
    for (int i = 0; i < K; i++) {
        hash = (hash * 33UL + seq[i]) % TABLE_SIZE;
    }
    return hash;
}

int main() {
    FILE *fp;
    char line[1024], *token;
    HashNode *table = calloc(TABLE_SIZE, sizeof(HashNode));

    fp = fopen("genome.fasta", "r");
    if (!fp) {
        perror("Error opening file");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)) {
        if (line[0] == '>') {
            token = strtok(line, ">\n");
            int index = strtoul(token + 1, NULL, 10) % TABLE_SIZE;
            continue;
        }
        char seq[K + 1];
        strncpy(seq, line, K);
        seq[K] = '\0';

        int index = hash(seq) % TABLE_SIZE;
        HashNode *node = &table[index];
        node->count++;
        strcpy(node->seq, seq);
    }

    fclose(fp);

    unsigned long long max_collision = 0;
    char most_common_kmer[K + 1];
    int most_common_index = -1;

    for (int i = 0; i < TABLE_SIZE; i++) {
        HashNode *node = &table[i];
        if (node->count > max_collision) {
            max_collision = node->count;
            most_common_index = i;
            strcpy(most_common_kmer, node->seq);
        }
    }

    printf("The most common %d-mer is: %s\n", K, most_common_kmer);

    free(table);

    return 0;
}