//Falcon-180B DATASET v1.0 Category: Image Classification system ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define NUM_CLASSES 3

typedef struct {
    char *name;
    int count;
} Class;

Class classes[NUM_CLASSES] = {{"Class 1", 0}, {"Class 2", 0}, {"Class 3", 0}};

void train(char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Error: could not open file %s\n", filename);
        exit(1);
    }

    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, file)) {
        int len = strlen(line);
        for (int i = 0; i < len; i++) {
            char c = tolower(line[i]);
            if (isalpha(c)) {
                int class_idx = rand() % NUM_CLASSES;
                classes[class_idx].count++;
                break;
            }
        }
    }

    fclose(file);
}

int classify(char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Error: could not open file %s\n", filename);
        exit(1);
    }

    char line[MAX_WORD_LENGTH];
    int max_count = 0;
    int max_class_idx = -1;

    while (fgets(line, MAX_WORD_LENGTH, file)) {
        int len = strlen(line);
        for (int i = 0; i < len; i++) {
            char c = tolower(line[i]);
            if (isalpha(c)) {
                int class_idx = rand() % NUM_CLASSES;
                classes[class_idx].count++;
                break;
            }
        }
    }

    for (int i = 0; i < NUM_CLASSES; i++) {
        if (classes[i].count > max_count) {
            max_count = classes[i].count;
            max_class_idx = i;
        }
    }

    printf("Classification result: %s\n", classes[max_class_idx].name);

    fclose(file);
    return max_class_idx;
}

int main() {
    train("train.txt");
    int num_files = 10;
    for (int i = 0; i < num_files; i++) {
        char filename[20];
        sprintf(filename, "file_%d.txt", i);
        classify(filename);
    }

    return 0;
}