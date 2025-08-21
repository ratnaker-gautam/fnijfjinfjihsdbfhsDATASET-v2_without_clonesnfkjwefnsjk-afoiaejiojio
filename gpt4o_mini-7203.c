//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: romantic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LINE_LENGTH 256
#define MAX_LINES 100

void enchant_text(const char* text, char* enchanted) {
    int i, j = 0;
    for (i = 0; text[i] != '\0'; i++) {
        if (text[i] == ' ') {
            enchanted[j++] = ' ';
            continue;
        }
        enchanted[j++] = text[i] + 1; // Shift the character by 1 for enchantment
    }
    enchanted[j] = '\0'; // Terminate the string
}

void process_poem(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Oh, the pain! The poem could not be found...\n");
        return;
    }

    char line[MAX_LINE_LENGTH];
    char enchanted[MAX_LINE_LENGTH];

    printf("Darling, let us traverse through this beautiful poem and infuse it with some magic:\n");
    
    while (fgets(line, sizeof(line), file)) {
        // Remove newline character, if any
        line[strcspn(line, "\n")] = 0;

        enchant_text(line, enchanted); // Enchant each line of the poem
        printf("Original: %s\n", line);
        printf("Enchanted: %s\n\n", enchanted);
    }
    
    fclose(file);
}

void write_love_letter(const char* filename) {
    FILE* file = fopen(filename, "w");
    if (file == NULL) {
        printf("Alas! Could not write the love letter...\n");
        return;
    }

    fprintf(file, "My Dearest,\n");
    fprintf(file, "In the garden of dreams, where roses bloom,\n");
    fprintf(file, "Your essence lingers, dispelling all gloom.\n");
    fprintf(file, "With every heartbeat, my love for you grows,\n");
    fprintf(file, "Like a river that flows, endlessly it goes.\n\n");

    fprintf(file, "Forever yours,\n");
    fprintf(file, "Your Romantic Poet.\n");

    fclose(file);
    printf("The love letter has been penned down, my heart's desire!\n");
}

int main() {
    const char* poem_filename = "romantic_poem.txt";
    const char* letter_filename = "love_letter.txt";

    write_love_letter(letter_filename); // Write the love letter first
    process_poem(poem_filename); // Then process the poem

    return 0;
}