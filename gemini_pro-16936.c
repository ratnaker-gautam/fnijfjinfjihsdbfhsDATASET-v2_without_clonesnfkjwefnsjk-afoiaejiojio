//GEMINI-pro DATASET v1.0 Category: Data recovery tool ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *data;
    size_t size;
} DataBlock;

typedef struct {
    char *name;
    size_t size;
    DataBlock *blocks;
    size_t num_blocks;
} File;

typedef struct {
    char *name;
    size_t size;
    File *files;
    size_t num_files;
} Directory;

typedef struct {
    char *name;
    size_t size;
    Directory *directories;
    size_t num_directories;
} Volume;

Volume *parse_volume(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        fprintf(stderr, "Error: could not open file %s\n", filename);
        return NULL;
    }

    Volume *volume = malloc(sizeof(Volume));
    if (volume == NULL) {
        fprintf(stderr, "Error: could not allocate memory for volume\n");
        fclose(fp);
        return NULL;
    }

    fread(&volume->size, sizeof(size_t), 1, fp);
    volume->name = malloc(volume->size + 1);
    if (volume->name == NULL) {
        fprintf(stderr, "Error: could not allocate memory for volume name\n");
        free(volume);
        fclose(fp);
        return NULL;
    }

    fread(volume->name, volume->size, 1, fp);
    volume->name[volume->size] = '\0';

    fread(&volume->num_directories, sizeof(size_t), 1, fp);
    volume->directories = malloc(volume->num_directories * sizeof(Directory));
    if (volume->directories == NULL) {
        fprintf(stderr, "Error: could not allocate memory for directories\n");
        free(volume->name);
        free(volume);
        fclose(fp);
        return NULL;
    }

    for (size_t i = 0; i < volume->num_directories; i++) {
        Directory *directory = &volume->directories[i];

        fread(&directory->size, sizeof(size_t), 1, fp);
        directory->name = malloc(directory->size + 1);
        if (directory->name == NULL) {
            fprintf(stderr, "Error: could not allocate memory for directory name\n");
            free(volume->name);
            free(volume->directories);
            free(volume);
            fclose(fp);
            return NULL;
        }

        fread(directory->name, directory->size, 1, fp);
        directory->name[directory->size] = '\0';

        fread(&directory->num_files, sizeof(size_t), 1, fp);
        directory->files = malloc(directory->num_files * sizeof(File));
        if (directory->files == NULL) {
            fprintf(stderr, "Error: could not allocate memory for files\n");
            free(directory->name);
            free(volume->name);
            free(volume->directories);
            free(volume);
            fclose(fp);
            return NULL;
        }

        for (size_t j = 0; j < directory->num_files; j++) {
            File *file = &directory->files[j];

            fread(&file->size, sizeof(size_t), 1, fp);
            file->name = malloc(file->size + 1);
            if (file->name == NULL) {
                fprintf(stderr, "Error: could not allocate memory for file name\n");
                free(directory->name);
                free(volume->name);
                free(volume->directories);
                free(volume);
                fclose(fp);
                return NULL;
            }

            fread(file->name, file->size, 1, fp);
            file->name[file->size] = '\0';

            fread(&file->num_blocks, sizeof(size_t), 1, fp);
            file->blocks = malloc(file->num_blocks * sizeof(DataBlock));
            if (file->blocks == NULL) {
                fprintf(stderr, "Error: could not allocate memory for data blocks\n");
                free(file->name);
                free(directory->name);
                free(volume->name);
                free(volume->directories);
                free(volume);
                fclose(fp);
                return NULL;
            }

            for (size_t k = 0; k < file->num_blocks; k++) {
                DataBlock *block = &file->blocks[k];

                fread(&block->size, sizeof(size_t), 1, fp);
                block->data = malloc(block->size);
                if (block->data == NULL) {
                    fprintf(stderr, "Error: could not allocate memory for data block\n");
                    free(file->blocks);
                    free(file->name);
                    free(directory->name);
                    free(volume->name);
                    free(volume->directories);
                    free(volume);
                    fclose(fp);
                    return NULL;
                }

                fread(block->data, block->size, 1, fp);
            }
        }
    }

    fclose(fp);

    return volume;
}

void print_volume(Volume *volume) {
    printf("Volume: %s\n", volume->name);
    printf("Size: %zu\n", volume->size);
    printf("Directories: %zu\n", volume->num_directories);

    for (size_t i = 0; i < volume->num_directories; i++) {
        Directory *directory = &volume->directories[i];

        printf("\tDirectory: %s\n", directory->name);
        printf("\tSize: %zu\n", directory->size);
        printf("\tFiles: %zu\n", directory->num_files);

        for (size_t j = 0; j < directory->num_files; j++) {
            File *file = &directory->files[j];

            printf("\t\tFile: %s\n", file->name);
            printf("\t\tSize: %zu\n", file->size);
            printf("\t\tBlocks: %zu\n", file->num_blocks);

            for (size_t k = 0; k < file->num_blocks; k++) {
                DataBlock *block = &file->blocks[k];

                printf("\t\t\tBlock: %zu\n", k);
                printf("\t\t\tSize: %zu\n", block->size);
                printf("\t\t\tData: %s\n", block->data);
            }
        }
    }
}

void free_volume(Volume *volume) {
    for (size_t i = 0; i < volume->num_directories; i++) {
        Directory *directory = &volume->directories[i];

        for (size_t j = 0; j < directory->num_files; j++) {
            File *file = &directory->files[j];

            for (size_t k = 0; k < file->num_blocks; k++) {
                DataBlock *block = &file->blocks[k];

                free(block->data);
            }

            free(file->blocks);
            free(file->name);
        }

        free(directory->files);
        free(directory->name);
    }

    free(volume->directories);
    free(volume->name);
    free(volume);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <volume file>\n", argv[0]);
        return 1;
    }

    Volume *volume = parse_volume(argv[1]);
    if (volume == NULL) {
        return 1;
    }

    print_volume(volume);

    free_volume(volume);

    return 0;
}