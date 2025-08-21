//MISTRAL-7B DATASET v1.0 Category: Metadata Extractor ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STRUCT_NAME MyCustomStruct
#define FIELD1_NAME field1
#define FIELD1_TYPE int
#define FIELD2_NAME field2
#define FIELD2_TYPE char

typedef struct {
    FIELD1_TYPE FIELD1_NAME;
    FIELD2_TYPE FIELD2_NAME;
} STRUCT_NAME;

void extract_metadata(const char* filename) {
    FILE* file = fopen(filename, "rb");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    fseek(file, 0, SEEK_END);
    size_t file_size = ftell(file);
    fseek(file, 0, SEEK_SET);

    if (file_size < sizeof(STRUCT_NAME)) {
        fprintf(stderr, "File too small\n");
        fclose(file);
        return;
    }

    STRUCT_NAME my_struct;
    fread(&my_struct, sizeof(STRUCT_NAME), 1, file);

    printf("Extracted metadata:\n");
    printf("Field 1: %d\n", my_struct.FIELD1_NAME);
    printf("Field 2: %s\n", my_struct.FIELD2_NAME);

    fclose(file);
}

int main(int argc, char** argv) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    extract_metadata(argv[1]);
    return 0;
}