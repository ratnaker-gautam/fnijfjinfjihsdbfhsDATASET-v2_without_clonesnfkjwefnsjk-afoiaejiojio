//GPT-4o-mini DATASET v1.0 Category: File handling ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to hold poem details
typedef struct {
    char title[100];
    char author[100];
    char content[1000];
} Poem;

// Function declarations
void writePoemToFile(const char *filename, Poem *poem);
void readPoemFromFile(const char *filename);
void displayPoem(Poem *poem);

int main() {
    Poem myPoem;

    // Gathering poem details
    printf("Enter the title of the poem: ");
    fgets(myPoem.title, sizeof(myPoem.title), stdin);
    myPoem.title[strcspn(myPoem.title, "\n")] = 0; // Remove newline

    printf("Enter the author's name: ");
    fgets(myPoem.author, sizeof(myPoem.author), stdin);
    myPoem.author[strcspn(myPoem.author, "\n")] = 0; // Remove newline

    printf("Enter the content of the poem (end with a line containing only 'END'): \n");
    char buffer[1000];
    myPoem.content[0] = '\0'; // Initialize content string.
    while (1) {
        fgets(buffer, sizeof(buffer), stdin);
        if (strcmp(buffer, "END\n") == 0) {
            break;
        }
        strncat(myPoem.content, buffer, sizeof(myPoem.content) - strlen(myPoem.content) - 1);
    }

    // Writing the poem to a file
    const char *filename = "my_poem.txt";
    writePoemToFile(filename, &myPoem);

    // Reading the poem back from the file
    printf("\nReading the poem from the file...\n");
    readPoemFromFile(filename);

    return 0;
}

// Function to write the poem to a text file
void writePoemToFile(const char *filename, Poem *poem) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        perror("Error opening file for writing");
        return;
    }

    // Writing the content to the file
    fprintf(file, "Title: %s\n", poem->title);
    fprintf(file, "Author: %s\n", poem->author);
    fprintf(file, "Content:\n%s", poem->content);
    fclose(file);
    printf("Poem successfully written to %s\n", filename);
}

// Function to read the poem from a text file
void readPoemFromFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file for reading");
        return;
    }

    char line[1000];
    printf("Poem content:\n");
    while (fgets(line, sizeof(line), file) != NULL) {
        printf("%s", line);
    }
    fclose(file);
}