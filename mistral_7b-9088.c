//MISTRAL-7B DATASET v1.0 Category: Metadata Extractor ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKEN_LEN 100
#define MAX_NUM_TOKENS 50
#define MAX_NUM_PROPS 20

typedef struct {
    char name[MAX_TOKEN_LEN];
    char type[MAX_TOKEN_LEN];
} property;

typedef struct {
    char name[MAX_TOKEN_LEN];
    int num_props;
    property props[MAX_NUM_PROPS];
} struct_tag;

typedef struct {
    int num_structs;
    struct_tag *structs;
} metadata;

void extract_property(char *token, property *prop) {
    strcpy(prop->name, token);
    *prop->type = '\0';
}

void extract_struct(char *line, metadata *meta) {
    struct_tag *new_struct = (struct_tag *)malloc(sizeof(struct_tag));
    char *token = strtok(line, " ");
    int i;

    strcpy(new_struct->name, token);
    new_struct->num_props = 0;

    meta->num_structs++;
    meta->structs = (struct_tag *)realloc(meta->structs, sizeof(struct_tag) * (meta->num_structs + 1));
    meta->structs[meta->num_structs - 1] = *new_struct;

    token = strtok(NULL, " ");
    while (token != NULL && meta->structs[meta->num_structs - 1].num_props < MAX_NUM_PROPS) {
        extract_property(token, &meta->structs[meta->num_structs - 1].props[meta->structs[meta->num_structs - 1].num_props]);
        meta->structs[meta->num_structs - 1].num_props++;
        token = strtok(NULL, " ");
    }
}

int main(int argc, char *argv[]) {
    metadata meta = {0};
    FILE *fp;
    char line[1024];

    if (argc != 2) {
        printf("Usage: %s <metadata_file>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror("Error opening file");
        return 1;
    }

    while (fgets(line, sizeof(line), fp) != NULL) {
        if (strstr(line, "struct") != NULL) {
            extract_struct(line, &meta);
        }
    }

    fclose(fp);

    printf("Metadata extracted:\n");
    for (int i = 0; i < meta.num_structs; i++) {
        printf("Struct: %s\n", meta.structs[i].name);
        printf("Properties:\n");
        for (int j = 0; j < meta.structs[i].num_props; j++) {
            printf("\t%s: %s\n", meta.structs[i].props[j].name, meta.structs[i].props[j].type);
        }
    }

    return 0;
}