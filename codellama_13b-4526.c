//Code Llama-13B DATASET v1.0 Category: Resume Parsing System ; Style: realistic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_ENTRIES 100

struct ResumeEntry {
    char* title;
    char* company;
    char* location;
    char* date_range;
    char* description;
};

struct ResumeEntry entries[MAX_NUM_ENTRIES];

int num_entries = 0;

void parse_resume(char* file_name) {
    FILE* file = fopen(file_name, "r");
    if (file == NULL) {
        printf("Error opening file\n");
        return;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file) != NULL) {
        char* title = strtok(line, " ");
        if (title == NULL) {
            continue;
        }

        char* company = strtok(NULL, " ");
        if (company == NULL) {
            continue;
        }

        char* location = strtok(NULL, " ");
        if (location == NULL) {
            continue;
        }

        char* date_range = strtok(NULL, " ");
        if (date_range == NULL) {
            continue;
        }

        char* description = strtok(NULL, " ");
        if (description == NULL) {
            continue;
        }

        entries[num_entries].title = title;
        entries[num_entries].company = company;
        entries[num_entries].location = location;
        entries[num_entries].date_range = date_range;
        entries[num_entries].description = description;
        num_entries++;
    }

    fclose(file);
}

void print_resume(struct ResumeEntry* entries, int num_entries) {
    for (int i = 0; i < num_entries; i++) {
        printf("Title: %s\n", entries[i].title);
        printf("Company: %s\n", entries[i].company);
        printf("Location: %s\n", entries[i].location);
        printf("Date Range: %s\n", entries[i].date_range);
        printf("Description: %s\n", entries[i].description);
        printf("\n");
    }
}

int main() {
    parse_resume("resume.txt");
    print_resume(entries, num_entries);
    return 0;
}