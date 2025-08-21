//MISTRAL-7B DATASET v1.0 Category: Digital Diary ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_MEMORIES 100
#define MEMORY_SIZE 256

typedef struct Memory {
    char title[MEMORY_SIZE];
    char description[MEMORY_SIZE];
    time_t timestamp;
} Memory;

Memory memories[MAX_MEMORIES];
int memory_count = 0;

void add_memory(const char* title, const char* description) {
    if (memory_count >= MAX_MEMORIES) {
        printf("Memory box is full. Cannot add new memory: \"%s\".\n", title);
        return;
    }

    strncpy(memories[memory_count].title, title, MEMORY_SIZE);
    strncpy(memories[memory_count].description, description, MEMORY_SIZE);
    memories[memory_count].timestamp = time(NULL);
    memory_count++;
}

void print_memory(int index) {
    if (index < 0 || index >= memory_count) {
        printf("Invalid memory index.\n");
        return;
    }

    printf("\nMemory #%d\nTitle: %s\nDescription: %s\nTimestamp: %s\n", index, memories[index].title, memories[index].description, ctime(&(memories[index].timestamp)));
}

int main() {
    char input_title[MEMORY_SIZE];
    char input_description[MEMORY_SIZE];
    int index;

    printf("Welcome to Lady Lovelace's Memory Box! \n");
    printf("Press 'q' to quit or enter to add a new memory.\n");

    while (getchar() != 'q') {
        printf("Title: ");
        fgets(input_title, MEMORY_SIZE, stdin);
        input_title[strcspn(input_title, "\n")] = '\0';

        printf("Description: ");
        fgets(input_description, MEMORY_SIZE, stdin);
        input_description[strcspn(input_description, "\n")] = '\0';

        add_memory(input_title, input_description);
    }

    printf("\nLoading existing memories...\n");

    for (index = 0; index < memory_count; index++) {
        print_memory(index);
    }

    return 0;
}