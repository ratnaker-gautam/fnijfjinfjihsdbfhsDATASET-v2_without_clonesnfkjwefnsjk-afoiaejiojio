//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_SIZE 1000

struct entry {
    time_t timestamp;
    char text[MAX_ENTRY_SIZE];
};

FILE *diary_file = NULL;

void *writer(void *arg) {
    char buffer[MAX_ENTRY_SIZE];
    while (fgets(buffer, MAX_ENTRY_SIZE, stdin)!= NULL) {
        struct entry entry;
        strncpy(entry.text, buffer, MAX_ENTRY_SIZE - 1);
        entry.text[MAX_ENTRY_SIZE - 1] = '\0';
        time(&entry.timestamp);

        if (fprintf(diary_file, "%ld: %s\n", entry.timestamp, entry.text) < 0) {
            fprintf(stderr, "Error writing to diary file.\n");
            exit(1);
        }

        if (fflush(diary_file)!= 0) {
            fprintf(stderr, "Error flushing diary file.\n");
            exit(1);
        }
    }
    return NULL;
}

void *reader(void *arg) {
    char buffer[MAX_ENTRY_SIZE];
    while (fgets(buffer, MAX_ENTRY_SIZE, diary_file)!= NULL) {
        printf("%s", buffer);
    }
    return NULL;
}

int main() {
    pthread_t writer_thread, reader_thread;
    char diary_filename[MAX_ENTRY_SIZE];

    printf("Enter diary filename: ");
    fgets(diary_filename, MAX_ENTRY_SIZE, stdin);
    diary_filename[strcspn(diary_filename, "\n")] = '\0';

    diary_file = fopen(diary_filename, "a+");
    if (diary_file == NULL) {
        fprintf(stderr, "Error opening diary file.\n");
        exit(1);
    }

    pthread_create(&writer_thread, NULL, writer, NULL);
    pthread_create(&reader_thread, NULL, reader, NULL);

    pthread_join(writer_thread, NULL);
    pthread_join(reader_thread, NULL);

    fclose(diary_file);
    return 0;
}