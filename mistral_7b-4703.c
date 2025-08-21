//MISTRAL-7B DATASET v1.0 Category: Metadata Extractor ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STRINGIZE(x) #x
#define XSTR(x) STRINGIZE(x)
#define SIZOF(type) (char)sizeof(type)

typedef struct _tag_metadata_s {
    char name[32];
    char type[32];
    char value[256];
} metadata_t;

typedef struct _tag_puzzle_s {
    int x, y;
    metadata_t* metadata;
} puzzle_t;

void extract_metadata(const char* code, puzzle_t* puzzle) {
    char* start, *end;
    int index = 0;

    start = strstr(code, "metadatum ");
    if (!start) {
        printf("Error: No metadata found in code.\n");
        return;
    }

    puzzle->metadata = (metadata_t*)calloc(1, sizeof(metadata_t));
    strncpy(puzzle->metadata->name, start + 11, 31);

    start += strlen(puzzle->metadata->name) + 1;
    start += strspn(start, " ");

    end = strstr(start, " : ");
    strncpy(puzzle->metadata->type, start, end - start);

    start += strlen(puzzle->metadata->type) + 2;
    strncpy(puzzle->metadata->value, start, 255);

    puzzle->x = atoi(XSTR(puzzle->metadata->name[3]));
    puzzle->y = atoi(XSTR(puzzle->metadata->name[6]));

    printf("Extracted metadata [%s] of type [%s] with value [%s] for coordinate [%d, %d]\n", puzzle->metadata->name, puzzle->metadata->type, puzzle->metadata->value, puzzle->x, puzzle->y);

    free(start);
}

int main() {
    const char code[] =
        "code_block_begins_here\n"
        "int __attribute__((metadatum(name=\"some_name_1\", type=\"int\" value=\"42\"))) x;\n"
        "float __attribute__((metadatum(name=\"some_name_2\", type=\"float\" value=\"3.14\"))) y;\n"
        "char __attribute__((metadatum(name=\"some_name_3\", type=\"char\" value=\"'A'\"))) z;\n"
        "code_block_ends_here\n";

    puzzle_t puzzle;
    extract_metadata(code, &puzzle);

    free(puzzle.metadata);
    return 0;
}