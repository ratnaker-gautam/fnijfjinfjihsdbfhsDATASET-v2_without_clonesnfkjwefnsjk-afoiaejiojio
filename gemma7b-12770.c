//Gemma-7B DATASET v1.0 Category: Antivirus scanner ; Style: imaginative
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BUFFER_SIZE 512

typedef struct Virus {
    char name[256];
    char description[512];
    int severity;
    struct Virus* next;
} Virus;

Virus* virus_list = NULL;

void add_virus(char* name, char* description, int severity) {
    Virus* new_virus = malloc(sizeof(Virus));
    strcpy(new_virus->name, name);
    strcpy(new_virus->description, description);
    new_virus->severity = severity;
    new_virus->next = virus_list;
    virus_list = new_virus;
}

void scan_system() {
    FILE* file_ptr = fopen("system.txt", "r");
    char buffer[MAX_BUFFER_SIZE];
    int i = 0;

    if (file_ptr == NULL) {
        return;
    }

    while (fgets(buffer, MAX_BUFFER_SIZE, file_ptr) != NULL) {
        for (i = 0; i < MAX_BUFFER_SIZE; i++) {
            if (buffer[i] == '\n') {
                buffer[i] = '\0';
            }
        }

        virus_scan(buffer);
    }

    fclose(file_ptr);
}

void virus_scan(char* file_contents) {
    char* virus_name = strstr(file_contents, "MalWare:");
    char* virus_description = strstr(file_contents, "Description:");
    int virus_severity = atoi(strstr(file_contents, "Severity:"));

    if (virus_name && virus_description && virus_severity) {
        add_virus(virus_name, virus_description, virus_severity);
    }
}

int main() {
    scan_system();

    Virus* current_virus = virus_list;
    while (current_virus) {
        printf("Name: %s\n", current_virus->name);
        printf("Description: %s\n", current_virus->description);
        printf("Severity: %d\n", current_virus->severity);
        printf("\n");

        current_virus = current_virus->next;
    }

    return 0;
}