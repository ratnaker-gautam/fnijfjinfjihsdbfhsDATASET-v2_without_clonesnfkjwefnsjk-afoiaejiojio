//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_FILENAME_LENGTH 256
#define BUFFER_SIZE 512
#define MAX_FILES 10

typedef struct {
    char filename[MAX_FILENAME_LENGTH];
    FILE *file_pointer;
    char buffer[BUFFER_SIZE];
    size_t size;
} File;

void recover_file(File *file) {
    file->file_pointer = fopen(file->filename, "r");
    if (file->file_pointer == NULL) {
        printf("Alas! Cannot find the file, dear Juliet: %s\n", file->filename);
        return;
    }
    printf("Ah! I have unearthed the mystic tome: %s\n", file->filename);
    
    fseek(file->file_pointer, 0, SEEK_END);
    file->size = ftell(file->file_pointer);
    fseek(file->file_pointer, 0, SEEK_SET);
    
    fread(file->buffer, sizeof(char), file->size, file->file_pointer);
    fclose(file->file_pointer);
    
    printf("Thou art saved! File contents retrieved: \n\n");
    printf("%s\n", file->buffer);
}

void prepare_files(File *files) {
    strcpy(files[0].filename, "forbidden_love.txt");
    strcpy(files[1].filename, "heart_break.txt");
    strcpy(files[2].filename, "fateful_meet.txt");
    strcpy(files[3].filename, "star_crossed.txt");
    strcpy(files[4].filename, "eternal_vows.txt");
}

void display_recovery_options() {
    printf("Which tale shall we dare to revive from the abyss of lost data?\n");
    printf("Enter the number (1-5):\n");
    printf("1. forbidden_love.txt\n");
    printf("2. heart_break.txt\n");
    printf("3. fateful_meet.txt\n");
    printf("4. star_crossed.txt\n");
    printf("5. eternal_vows.txt\n");
}

int main() {
    File files[MAX_FILES];
    prepare_files(files);
    
    display_recovery_options();
    int choice;
    scanf("%d", &choice);
    
    if (choice < 1 || choice > 5) {
        printf("Oh, what light through yonder window breaks? A choice unmade, alas!\n");
        return 1;
    }

    recover_file(&files[choice - 1]);

    return 0;
}