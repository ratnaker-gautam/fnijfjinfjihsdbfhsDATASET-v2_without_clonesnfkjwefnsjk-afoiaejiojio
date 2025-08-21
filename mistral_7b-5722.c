//MISTRAL-7B DATASET v1.0 Category: Resume Parsing System ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 256
#define NUM_CATEGORIES 5

// Define structures for resume components
typedef struct {
    char name[50];
    int value;
} Category;

typedef struct {
    char name[50];
    Category categories[NUM_CATEGORIES];
} Resume;

// Function to calculate the Shannon entropy of a given array
double shannon_entropy(int *data, int length) {
    int sum = 0;
    double entropy = 0;

    for (int i = 0; i < length; i++) {
        sum += data[i];
    }

    for (int i = 0; i < length; i++) {
        double probability = (double) data[i] / sum;
        entropy += probability * log2(probability);
    }

    return entropy;
}

// Function to process a line of the resume and extract information
void process_line(char *line, Resume *resume) {
    char category_name[50];
    char value_string[50];
    int category_index;

    // Parse the line into category and value
    sscanf(line, "%s %s", category_name, value_string);

    // Convert value string to number and add to category count
    int value = atoi(value_string);
    for (category_index = 0; category_index < NUM_CATEGORIES; category_index++) {
        if (strcmp(resume->categories[category_index].name, category_name) == 0) {
            resume->categories[category_index].value += value;
            break;
        }
    }

    // If category not found, add it
    if (category_index == NUM_CATEGORIES) {
        strcpy(resume->categories[category_index].name, category_name);
        resume->categories[category_index].value = value;
    }
}

int main(int argc, char **argv) {
    char line[MAX_LINE_LENGTH];
    Resume resume;
    int category_counts[NUM_CATEGORIES] = {0};

    // Initialize resume components
    strcpy(resume.categories[0].name, "Experience");
    strcpy(resume.categories[1].name, "Education");
    strcpy(resume.categories[2].name, "Skills");
    strcpy(resume.categories[3].name, "Projects");
    strcpy(resume.categories[4].name, "Certifications");

    // Parse resume line by line
    while (fgets(line, sizeof(line), stdin) != NULL) {
        process_line(line, &resume);
    }

    // Calculate Shannon entropy for each category
    double entropies[NUM_CATEGORIES];
    for (int i = 0; i < NUM_CATEGORIES; i++) {
        entropies[i] = shannon_entropy(&resume.categories[i].value, 1);
    }

    // Print results
    printf("Shannon entropies for each category:\n");
    for (int i = 0; i < NUM_CATEGORIES; i++) {
        printf("%s: %f\n", resume.categories[i].name, entropies[i]);
    }

    return 0;
}