//Falcon-180B DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CLUSTERS 10
#define MAX_WORDS 1000

typedef struct {
    char word[100];
    int cluster;
} Word;

typedef struct {
    int count;
    Word words[MAX_WORDS];
} Cluster;

void initialize_clusters(Cluster clusters[MAX_CLUSTERS]) {
    for (int i = 0; i < MAX_CLUSTERS; i++) {
        clusters[i].count = 0;
    }
}

int find_empty_cluster(Cluster clusters[MAX_CLUSTERS]) {
    for (int i = 0; i < MAX_CLUSTERS; i++) {
        if (clusters[i].count == 0) {
            return i;
        }
    }
    return -1;
}

void add_word_to_cluster(Cluster* cluster, char* word) {
    Word new_word = {.word = strdup(word),.cluster = (*cluster).count };
    if ((*cluster).count < MAX_WORDS) {
        (*cluster).words[(*cluster).count] = new_word;
        (*cluster).count++;
    }
}

int main() {
    FILE* input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    char word[100];
    Cluster clusters[MAX_CLUSTERS];
    initialize_clusters(clusters);

    while (fscanf(input_file, "%s", word)!= EOF) {
        int cluster_index = find_empty_cluster(clusters);
        if (cluster_index == -1) {
            printf("Maximum number of clusters reached.\n");
            break;
        }
        add_word_to_cluster(&clusters[cluster_index], word);
    }

    fclose(input_file);

    printf("Clustering results:\n");
    for (int i = 0; i < MAX_CLUSTERS; i++) {
        if (clusters[i].count > 0) {
            printf("Cluster %d:\n", i);
            for (int j = 0; j < clusters[i].count; j++) {
                printf("%s\n", clusters[i].words[j].word);
            }
        }
    }

    return 0;
}