//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PAGE_SIZE 20
#define MAX_FILENAME_LEN 100

void display_page(char* buffer, int start_line, int total_lines) {
    int end_line = start_line + PAGE_SIZE < total_lines ? start_line + PAGE_SIZE : total_lines;
    for (int i = start_line; i < end_line; i++) {
        printf("%s", buffer + i * 256); // Assuming each line is less than 256 characters
    }
    printf("\n");
}

int count_lines(FILE *file) {
    int count = 0;
    char line[256];
    while (fgets(line, sizeof(line), file)) {
        count++;
    }
    rewind(file);
    return count;
}

void read_ebook(const char* filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Error opening file.\n");
        return;
    }

    int total_lines = count_lines(file);
    char *buffer = malloc(total_lines * 256);
    
    if (!buffer) {
        printf("Memory allocation failed.\n");
        fclose(file);
        return;
    }
    
    for (int i = 0; i < total_lines; i++) {
        fgets(buffer + i * 256, 256, file);
    }
    
    fclose(file);

    int current_page = 0;
    char command[10];

    while (1) {
        printf("\n--- Page %d ---\n", current_page + 1);
        display_page(buffer, current_page * PAGE_SIZE, total_lines);
        
        if (current_page * PAGE_SIZE + PAGE_SIZE >= total_lines) {
            printf("You've reached the end of the ebook.\n");
            break;
        }

        printf("Enter 'n' for next page, 'p' for previous page, or 'q' to quit: ");
        fgets(command, sizeof(command), stdin);
        
        if (strncmp(command, "n", 1) == 0) {
            current_page++;
        } else if (strncmp(command, "p", 1) == 0 && current_page > 0) {
            current_page--;
        } else if (strncmp(command, "q", 1) == 0) {
            break;
        } else {
            printf("Invalid command. Try again.\n");
        }
    }
    
    free(buffer);
}

int main() {
    char filename[MAX_FILENAME_LEN];

    printf("Enter the ebook file name: ");
    fgets(filename, sizeof(filename), stdin);
    
    // Remove newline character from filename
    filename[strcspn(filename, "\n")] = 0;

    read_ebook(filename);
    
    return 0;
}