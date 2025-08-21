//GEMINI-pro DATASET v1.0 Category: File handling ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char **argv) {
    // Wow! You're really going to be surprised by this program!
    
    FILE *fp;
    char buffer[1024];
    int i, j, k;
    
    // Open the file for reading.
    fp = fopen("surprise.txt", "r");
    
    // Check if the file was opened successfully.
    if (fp == NULL) {
        printf("Error opening file!");
        exit(1);
    }
    
    // Read the file into a buffer.
    i = fread(buffer, 1024, 1, fp);
    
    // Close the file.
    fclose(fp);
    
    // Print the buffer.
    for (j = 0; j < i; j++) {
        printf("%c", buffer[j]);
    }
    
    // Now, let's do something really surprising!
    
    // Reverse the buffer.
    for (j = 0, k = i - 1; j < k; j++, k--) {
        char temp = buffer[j];
        buffer[j] = buffer[k];
        buffer[k] = temp;
    }
    
    // Print the reversed buffer.
    for (j = 0; j < i; j++) {
        printf("%c", buffer[j]);
    }
    
    // Print a newline.
    printf("\n");
    
    return 0;
}