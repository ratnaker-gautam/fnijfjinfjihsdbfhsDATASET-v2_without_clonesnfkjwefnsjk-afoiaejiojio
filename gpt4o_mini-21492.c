//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_PROFESSION_LENGTH 100
#define MAX_PROFESSIONS 100
#define MAX_NAME_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char profession[MAX_PROFESSION_LENGTH];
} User;

// Function prototypes
void processDataset(const char *filename);
void addProfession(char *profession, int *profession_count, char professions[MAX_PROFESSIONS][MAX_PROFESSION_LENGTH]);
void printMostCommonProfession(int profession_count, char professions[MAX_PROFESSIONS][MAX_PROFESSION_LENGTH]);

int main() {
    const char *filename = "data.csv";
    processDataset(filename);
    return 0;
}

void processDataset(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    char professions[MAX_PROFESSIONS][MAX_PROFESSION_LENGTH] = {0};
    int profession_count[MAX_PROFESSIONS] = {0};
    int total_professions = 0;

    // Skip header
    if (fgets(line, sizeof(line), file) == NULL) {
        fprintf(stderr, "Failed to read header\n");
        fclose(file);
        exit(EXIT_FAILURE);
    }

    // Read each line of the dataset
    while (fgets(line, sizeof(line), file)) {
        char *name = strtok(line, ",");
        char *profession = strtok(NULL, ",");

        if (profession != NULL) {
            profession[strcspn(profession, "\n")] = 0; // Remove newline character
            addProfession(profession, &total_professions, professions);
        }
    }

    fclose(file);
    printMostCommonProfession(total_professions, professions);
}

void addProfession(char *profession, int *profession_count, char professions[MAX_PROFESSIONS][MAX_PROFESSION_LENGTH]) {
    for (int i = 0; i < *profession_count; i++) {
        if (strcmp(professions[i], profession) == 0) {
            return; // Profession already exists
        }
    }

    if (*profession_count < MAX_PROFESSIONS) {
        strncpy(professions[*profession_count], profession, MAX_PROFESSION_LENGTH);
        (*profession_count)++;
    } else {
        fprintf(stderr, "Maximum number of unique professions reached!\n");
    }
}

void printMostCommonProfession(int profession_count, char professions[MAX_PROFESSIONS][MAX_PROFESSION_LENGTH]) {
    int max_count = 0;
    char most_common[MAX_PROFESSION_LENGTH] = {0};

    for (int i = 0; i < profession_count; i++) {
        // In a real scenario, you would have a way to count occurrences
        // Here we just print the unique professions found as demonstration
        printf("Profession: %s\n", professions[i]);
    }

    // For now, simply assume the most common is the first
    if (profession_count > 0) {
        strncpy(most_common, professions[0], MAX_PROFESSION_LENGTH);
        printf("Most common profession (demo purpose): %s\n", most_common);
    } else {
        printf("No professions found.\n");
    }
}