//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>

// Function to create a bold and red HTML span tag for text
void createStyledText(const char *word, char *styledText) {
    sprintf(styledText, "<span style='color:red; font-weight:bold;'>%s</span>", word);
}

// Function to read file content and replace the specified word with styled text
void replaceWordInFile(const char *filename, const char *targetWord) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        return;
    }

    // Create a temporary file to write modified content
    char tempFilename[] = "temp.txt";
    FILE *tempFile = fopen(tempFilename, "w+");
    if (!tempFile) {
        perror("Error creating temporary file");
        fclose(file);
        return;
    }

    char buffer[1024];
    char styledText[1024];
    createStyledText(targetWord, styledText);

    // Read original file line by line
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        char *pos;
        while ((pos = strstr(buffer, targetWord)) != NULL) {
            // Write part before the targetWord
            *pos = '\0';
            fprintf(tempFile, "%s%s", buffer, styledText);
            // Move buffer pointer to the end of the matched word
            strcpy(buffer, pos + strlen(targetWord));
        }
        fprintf(tempFile, "%s", buffer);
    }

    fclose(file);
    fclose(tempFile);

    // Replace the old file with the new file
    remove(filename);
    rename(tempFilename, filename);
}

// Simulate a plugin loading function
void loadPlugin() {
    const char *targetWord = "Brave"; // Word to style
    const char *filename = "webpage.html"; // Example HTML page

    printf("Loading plugin to style the word '%s' in '%s'\n", targetWord, filename);
    replaceWordInFile(filename, targetWord);
    printf("Plugin executed successfully!\n");
}

int main() {
    printf("Web Browser Text Styler Plugin\n");
    printf("This plugin will highlight the word 'Brave' in your webpage.\n");

    // Simulating plugin load
    loadPlugin();

    // Your program's main loop would go here, in a real-world scenario
    // For demonstration, we just exit after the plugin runs
    return 0;
}