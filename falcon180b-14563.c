//Falcon-180B DATASET v1.0 Category: Building a CSV Reader ; Style: funny
/*
Hey there, welcome to my hilarious CSV reader program!
I hope you're ready for some laughs and some serious coding.
Let's get started!
*/

#include <stdio.h>
#include <stdlib.h>

#define MAX_LINE_SIZE 1000 // Maximum size of a line in the CSV file
#define MAX_FIELDS 1000 // Maximum number of fields in a line

typedef struct {
    char *data; // Pointer to the data in the field
    int size; // Size of the data in the field
} Field;

typedef struct {
    int num_fields; // Number of fields in the line
    Field fields[MAX_FIELDS]; // Array of fields
} Line;

void read_csv_file(FILE *fp, Line *line) {
    char line_buffer[MAX_LINE_SIZE]; // Buffer to store the line
    int i = 0; // Index for the fields array

    // Read the line from the file
    fgets(line_buffer, MAX_LINE_SIZE, fp);

    // Remove the newline character from the end of the line
    line_buffer[strcspn(line_buffer, "\n")] = '\0';

    // Split the line into fields
    char *token = strtok(line_buffer, ",");
    while (token!= NULL) {
        if (i >= MAX_FIELDS) {
            printf("Error: Too many fields in line!\n");
            exit(1);
        }
        line->fields[i].data = token;
        line->fields[i].size = strlen(token);
        i++;
        token = strtok(NULL, ",");
    }
    line->num_fields = i;
}

void print_line(Line *line) {
    for (int i = 0; i < line->num_fields; i++) {
        printf("%s ", line->fields[i].data);
    }
    printf("\n");
}

int main() {
    FILE *fp;
    fp = fopen("example.csv", "r");
    if (fp == NULL) {
        printf("Error: Could not open file!\n");
        exit(1);
    }

    Line line;
    while (fscanf(fp, "%*c")!= EOF) {
        read_csv_file(fp, &line);
        print_line(&line);
    }

    fclose(fp);
    return 0;
}