//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FIELD_LENGTH 256
#define MAX_FIELDS 100
#define MAX_SECTIONS 10

typedef struct {
    char *name;
    char *value;
} Field;

typedef struct {
    char *section;
    Field fields[MAX_FIELDS];
    int num_fields;
} Section;

void parse_line(char *line, Section *section) {
    char *key, *value;
    int i;

    if (line[0] == '[') {
        key = line + 1;
        while (*key!= ']' && *key!= '\0') key++;
        *key = '\0';
        section->section = strdup(key + 1);
        section->num_fields = 0;
    }
    else if (section->section!= NULL) {
        key = strtok(line, ":");
        value = strtok(NULL, ":");
        if (key!= NULL && value!= NULL && section->num_fields < MAX_FIELDS) {
            section->fields[section->num_fields].name = strdup(key);
            section->fields[section->num_fields].value = strdup(value);
            section->num_fields++;
        }
    }
}

void print_section(Section *section) {
    int i;

    printf("Section: %s\n", section->section);
    for (i = 0; i < section->num_fields; i++) {
        printf("%s: %s\n", section->fields[i].name, section->fields[i].value);
    }
}

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    Section current_section;

    if (argc!= 2) {
        printf("Usage: %s <resume.txt>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    current_section.section = NULL;
    current_section.num_fields = 0;

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        parse_line(line, &current_section);
    }

    fclose(fp);

    if (current_section.section!= NULL) {
        print_section(&current_section);
    }

    return 0;
}