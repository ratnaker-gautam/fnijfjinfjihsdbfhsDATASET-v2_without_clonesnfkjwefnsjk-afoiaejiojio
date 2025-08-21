//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_FILE_NAME_LEN 256
#define MAX_METADATA_LEN 1024

typedef struct {
    char file_name[MAX_FILE_NAME_LEN];
    time_t modified_time;
    char metadata[MAX_METADATA_LEN];
} file_metadata_t;

void *metadata_extractor_thread(void *args) {
    char *file_path = (char *) args;
    file_metadata_t metadata;

    memset(&metadata, 0, sizeof(file_metadata_t));
    strncpy(metadata.file_name, file_path, MAX_FILE_NAME_LEN);

    FILE *fp = fopen(file_path, "r");
    if (fp == NULL) {
        strncpy(metadata.metadata, "File not found", MAX_METADATA_LEN);
    } else {
        fseek(fp, 0, SEEK_END);
        metadata.modified_time = ftell(fp);
        fclose(fp);

        fp = fopen(file_path, "r");
        if (fp == NULL) {
            strncpy(metadata.metadata, "File not found", MAX_METADATA_LEN);
        } else {
            char line[MAX_METADATA_LEN];
            while (fgets(line, MAX_METADATA_LEN, fp)!= NULL) {
                strncat(metadata.metadata, line, MAX_METADATA_LEN);
            }
            fclose(fp);
        }
    }

    pthread_exit(0);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <file_path>\n", argv[0]);
        return 1;
    }

    char file_path[MAX_FILE_NAME_LEN];
    strncpy(file_path, argv[1], MAX_FILE_NAME_LEN);

    pthread_t thread_id;
    pthread_create(&thread_id, NULL, metadata_extractor_thread, (void *) file_path);

    void *result;
    pthread_join(thread_id, &result);

    file_metadata_t *metadata = (file_metadata_t *) result;

    printf("File name: %s\n", metadata->file_name);
    printf("Modified time: %s\n", ctime(&metadata->modified_time));
    printf("Metadata:\n%s\n", metadata->metadata);

    return 0;
}