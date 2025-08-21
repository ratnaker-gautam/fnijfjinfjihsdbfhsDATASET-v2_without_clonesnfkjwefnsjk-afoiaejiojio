//MISTRAL-7B DATASET v1.0 Category: Building a CSV Reader ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char name[100];
    int deed;
} knight;

knight parse_line(char* line);

int main() {
    FILE *csv_file;
    knight knight_data;
    int line_number = 1;

    csv_file = fopen("Chivalry.csv", "r");
    if (csv_file == NULL) {
        printf("Error: Unable to open the CSV file.\n");
        return 1;
    }

    while (fgets(knight_data.name, sizeof(knight_data.name), csv_file) != NULL) {
        knight_data = parse_line(knight_data.name);
        printf("Line %d: %s, Deed: %d\n", line_number++, knight_data.name, knight_data.deed);

        char* token;
        char delimiter[] = ",";
        char* line = knight_data.name;

        token = strtok(line, delimiter);
        int i = 0;
        while (token != NULL) {
            if (i > 0) {
                if (isdigit(*token)) {
                    knight_data.deed = atoi(token);
                }
            }
            token = strtok(NULL, delimiter);
            i++;
        }
    }

    fclose(csv_file);
    return 0;
}

knight parse_line(char* line) {
    knight knight_data;
    strcpy(knight_data.name, line);
    return knight_data;
}