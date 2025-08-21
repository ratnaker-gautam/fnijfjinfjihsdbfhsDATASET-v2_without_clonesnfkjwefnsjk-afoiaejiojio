//MISTRAL-7B DATASET v1.0 Category: Metadata Extractor ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#define PI 3.1415926535897932384626433832795
#define METADATA_MAGIC "METADATA_SURREAL"

typedef struct {
    char magic[sizeof(METADATA_MAGIC)];
    int line_count;
    double dream_level;
    char *most_recent_dream;
} metadata;

metadata extract_metadata(FILE *file) {
    metadata meta;
    char line[1024];
    int line_number = 0;
    double dream_level_sum = 0;

    strcpy(meta.magic, METADATA_MAGIC);

    while (fgets(line, sizeof(line), file) != NULL) {
        line_number++;
        size_t dream_length = strlen(line) - strlen(strchr(line, '\n'));
        char *dream = malloc(dream_length + 1);
        strncpy(dream, line, dream_length + 1);
        double dream_intensity = atan2(sin(strlen(dream) * PI / 2), cos(strlen(dream) * PI / 2)) * 180 / PI;
        dream_level_sum += dream_intensity;
        meta.most_recent_dream = realloc(meta.most_recent_dream, line_number * sizeof(char *));
        meta.most_recent_dream[line_number - 1] = dream;
    }
    meta.line_count = line_number;
    meta.dream_level = dream_level_sum / line_number;

    return meta;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    metadata meta = extract_metadata(file);
    fclose(file);

    printf("Extracted metadata:\n");
    printf("----------------------\n");
    printf("Magic: %s\n", meta.magic);
    printf("Line count: %d\n", meta.line_count);
    printf("Average dream intensity: %.2f\n", meta.dream_level);

    printf("\nRecent dreams:\n");
    printf("---------------");

    for (int i = 0; i < meta.line_count; i++) {
        printf("\n%s", meta.most_recent_dream[i]);
    }

    for (int i = 0; i < meta.line_count; i++) {
        free(meta.most_recent_dream[i]);
    }
    free(meta.most_recent_dream);

    return 0;
}