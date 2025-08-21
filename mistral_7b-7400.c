//MISTRAL-7B DATASET v1.0 Category: Resume Parsing System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LENGTH 50
#define MAX_LINE_LENGTH 100
#define MAX_KEY_LENGTH 20
#define MAX_VALUE_LENGTH 80
#define MAX_SECTIONS 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} ResumeEntry;

typedef struct {
    int num_entries;
    ResumeEntry entries[MAX_SECTIONS];
} Resume;

void parse_line(char *line, Resume *resume) {
    ResumeEntry *entry = NULL;
    char name[MAX_NAME_LENGTH], key[MAX_KEY_LENGTH];
    char *token = strtok(line, ":");

    if (!token) return;

    strcpy(name, token);
    entry = &resume->entries[resume->num_entries++];

    token = strtok(NULL, ":");
    if (!token) return;

    strcpy(entry->key, token);

    token = strtok(NULL, "\n");
    if (token) {
        strcpy(entry->value, token);
    } else {
        strcpy(entry->value, "");
    }
}

int main(int argc, char *argv[]) {
    FILE *file;
    char buffer[MAX_LINE_LENGTH];
    Resume resume;

    if (argc != 2) {
        printf("Usage: %s <resume_file>\n", argv[0]);
        return 1;
    }

    resume.num_entries = 0;

    if ((file = fopen(argv[1], "r")) == NULL) {
        perror("Error opening file");
        return 1;
    }

    while (fgets(buffer, sizeof(buffer), file)) {
        parse_line(buffer, &resume);
    }

    fclose(file);

    printf("Parsed Resume:\n");
    for (int i = 0; i < resume.num_entries; ++i) {
        printf("%s: %s\n", resume.entries[i].key, resume.entries[i].value);
    }

    return 0;
}