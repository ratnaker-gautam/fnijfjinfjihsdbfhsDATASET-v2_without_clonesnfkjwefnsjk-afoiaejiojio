//LLAMA2-13B DATASET v1.0 Category: System administration ; Style: romantic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/mman.h>

#define MAX_LINE_LENGTH 1024
#define MAX_POEMS 10

struct poem {
    char *title;
    char *text;
};

int main() {
    struct poem poems[MAX_POEMS];
    int i;

    // Initialize poems array
    for (i = 0; i < MAX_POEMS; i++) {
        poems[i].title = NULL;
        poems[i].text = NULL;
    }

    // Read poems from file
    FILE *fp = fopen("poems.txt", "r");
    if (fp == NULL) {
        perror("Error opening poems file");
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, fp) != NULL) {
        // Check if line is empty or contains only whitespace
        if (strchr(line, '\n') != NULL || strchr(line, ' ') == NULL) {
            continue;
        }

        // Extract title and text from line
        char *title = strtok(line, " ");
        char *text = strtok(NULL, "\n");

        // Add poem to array
        poems[i].title = title;
        poems[i].text = text;
        i++;
    }

    // Mmap memory for poems array
    void *addr = mmap(NULL, sizeof(poems), PROT_READ, MAP_PRIVATE, -1, 0);
    if (addr == MAP_FAILED) {
        perror("Error mmapping memory");
        return 1;
    }

    // Write poems to file
    FILE *fp_out = fopen("output.txt", "w");
    if (fp_out == NULL) {
        perror("Error opening output file");
        munmap(addr, sizeof(poems));
        return 1;
    }

    for (i = 0; i < MAX_POEMS; i++) {
        fprintf(fp_out, "%s\n%s\n", poems[i].title, poems[i].text);
    }

    // Unmap memory
    munmap(addr, sizeof(poems));

    return 0;
}