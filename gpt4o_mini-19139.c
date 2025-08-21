//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_TAG_LENGTH 100

// Function to trim whitespace
char *trim_whitespace(char *str) {
    char *end;

    // Trim leading space
    while (*str == ' ') str++;
    if (*str == 0) return str;

    // Trim trailing space
    end = str + strlen(str) - 1;
    while (end > str && *end == ' ') end--;
    *(end + 1) = 0;

    return str;
}

// Function to parse lines and extract tags
void parse_line(const char *line) {
    char tag[MAX_TAG_LENGTH];
    char value[MAX_LINE_LENGTH];
    int i = 0, j = 0;
    int in_tag = 0, in_value = 0;

    // Go through entire line
    while (line[i] != '\0') {
        if (line[i] == '<') {
            in_tag = 1;
            j = 0;
            i++; // move past '<'
            while (line[i] != '>' && line[i] != '\0') {
                tag[j++] = line[i++];
            }
            tag[j] = '\0';
            in_tag = 0;
            printf("Found tag: %s\n", tag);
        } else if (line[i] != ' ' && line[i] != '\n') {
            in_value = 1;
            j = 0;
            while (line[i] != '<' && line[i] != '\0') {
                value[j++] = line[i++];
            }
            value[j] = '\0';
            in_value = 0;
            printf("Found value: %s\n", trim_whitespace(value));
        }
        i++;
    }
}

// Read the XML file and parse its content
void read_xml(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Unable to open file");
        return;
    }

    char line[MAX_LINE_LENGTH];

    // Read each line from the file
    while (fgets(line, sizeof(line), file)) {
        printf("Parsing line: %s", line);
        parse_line(line);
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <file.xml>\n", argv[0]);
        return 1;
    }

    printf("Starting XML Parser for file: %s\n", argv[1]);
    read_xml(argv[1]);

    printf("Parsing complete!\n");
    return 0;
}