//GPT-4o-mini DATASET v1.0 Category: File handling ; Style: funny
#include <stdio.h>
#include <stdlib.h>

void writeFunnyPoetry(FILE *file) {
    fprintf(file, "Roses are red,\n");
    fprintf(file, "Violets are blue,\n");
    fprintf(file, "C is a language,\n");
    fprintf(file, "That makes me go 'Woohoo!'\n\n");
    
    fprintf(file, "In Byteville there's a cat,\n");
    fprintf(file, "Who dances on a mat,\n");
    fprintf(file, "With a mouse in his hat,\n");
    fprintf(file, "And dreams of eating a bat.\n\n");

    fprintf(file, "A dog named Coder Dan,\n");
    fprintf(file, "Wrote code as fast as he can,\n");
    fprintf(file, "But he chased a garbage can,\n");
    fprintf(file, "And now he's part of the plan!\n");
}

void readFunnyPoetry(FILE *file) {
    char ch;
    printf("Reading the hilarious poems from Byteville...\n\n");
    while ((ch = fgetc(file)) != EOF) {
        putchar(ch);
    }
    printf("\nEnd of poems! That was " "paw-some!\n");
}

int main() {
    FILE *file;

    printf("Welcome to Byteville Poetry Reading!\n");
    printf("We will write some funny poems into a file and read them out loud.\n");

    // Open the file for writing
    file = fopen("funny_poems.txt", "w");
    if (file == NULL) {
        perror("Oh no! The file couldn't be opened for writing. Is the world ending?");
        return EXIT_FAILURE;
    }
    
    // Write poems to the file
    writeFunnyPoetry(file);
    printf("Poems have been written to the file 'funny_poems.txt'.\n");
    
    // Close the file after writing
    fclose(file);

    // Open the file for reading
    file = fopen("funny_poems.txt", "r");
    if (file == NULL) {
        perror("Oh no! The file couldn't be opened for reading. Is the world really ending?");
        return EXIT_FAILURE;
    }
    
    // Read and print poems from the file
    readFunnyPoetry(file);
    
    // Close the file after reading
    fclose(file);
    
    printf("The poetic journey has ended! Until next time in Byteville...\n");
    
    return EXIT_SUCCESS;
}