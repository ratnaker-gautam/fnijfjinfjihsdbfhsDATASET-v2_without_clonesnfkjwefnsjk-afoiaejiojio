//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    char *virus_signature = "I am a virus";
    int virus_signature_length = strlen(virus_signature);
    char *file_contents = NULL;
    int file_contents_length = 0;
    int found_virus = 0;

    printf("Enter file path: ");
    scanf("%s", file_contents);

    FILE *file = fopen(file_contents, "r");
    if (file == NULL) {
        printf("Error: File not found.\n");
        exit(1);
    }

    fseek(file, 0, SEEK_END);
    file_contents_length = ftell(file);
    rewind(file);

    file_contents = malloc(file_contents_length + 1);
    if (file_contents == NULL) {
        printf("Error: Memory allocation failed.\n");
        exit(1);
    }

    fread(file_contents, file_contents_length, 1, file);
    file_contents[file_contents_length] = '\0';

    char *current_position = file_contents;
    while ((current_position = strstr(current_position, virus_signature))!= NULL) {
        found_virus = 1;
        printf("Virus found at position %d.\n", current_position - file_contents);
        current_position += virus_signature_length;
    }

    if (found_virus) {
        printf("File is infected with a virus.\n");
    } else {
        printf("File is clean.\n");
    }

    free(file_contents);
    fclose(file);

    return 0;
}