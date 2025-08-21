//Falcon-180B DATASET v1.0 Category: File Backup System ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 2048
#define MAX_BACKUP_SIZE 1000000 // 1 MB

char backup_buffer[MAX_BACKUP_SIZE];
int backup_index = 0;

void backup_file(FILE *file) {
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        int line_length = strlen(line);
        if (backup_index + line_length + 1 >= MAX_BACKUP_SIZE) {
            printf("Backup buffer is full. Aborting backup.\n");
            exit(1);
        }
        strcat(backup_buffer, line);
        backup_index += line_length;
        backup_buffer[backup_index] = '\n';
        backup_index++;
    }
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    FILE *input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error opening input file: %s\n", argv[1]);
        return 1;
    }

    FILE *output_file = fopen(argv[2], "w");
    if (output_file == NULL) {
        printf("Error opening output file: %s\n", argv[2]);
        fclose(input_file);
        return 1;
    }

    backup_index = 0;
    backup_buffer[0] = '\0';
    backup_file(input_file);

    fprintf(output_file, "Backup of %s:\n", argv[1]);
    fprintf(output_file, "%s", backup_buffer);

    fclose(input_file);
    fclose(output_file);

    printf("Backup complete.\n");
    return 0;
}