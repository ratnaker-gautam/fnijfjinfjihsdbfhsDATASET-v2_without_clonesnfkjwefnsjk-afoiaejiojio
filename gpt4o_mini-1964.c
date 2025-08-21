//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// The secret love letters between Romeo and Juliet

void writeLoveLetter(char *to, char *from, char *content) {
    char letter[256];
    snprintf(letter, sizeof(letter), "To my dearest %s,\n\n%s\n\nYours forever,\n%s", to, content, from);
    printf("%s\n", letter);
}

void editLoveLetter(char *content, const char *oldWord, const char *newWord) {
    char *pos, temp[256];
    int index = 0;
    int oldWordLen = strlen(oldWord);

    // Find the position of the word to be replaced
    while ((pos = strstr(content, oldWord)) != NULL) {
        // Copy the content before the old word
        strncpy(temp + index, content, pos - content);
        index += pos - content;
        
        // Copy the new word
        strcpy(temp + index, newWord);
        index += strlen(newWord);
        
        // Move the pointer past the old word
        content = pos + oldWordLen;
    }
    
    // Copy the remaining content
    strcpy(temp + index, content);
    
    // Replace original content with modified content
    strcpy(content, temp);
}

void shareSecret(char *content) {
    printf("Sharing the secret content:\n");
    printf("%s\n", content);
}

int main() {
    // The star-crossed lovers
    char romeo[] = "Romeo Montague";
    char juliet[] = "Juliet Capulet";

    // Content of their love letter
    char loveContent[256] = "Oh, my beloved, these nights grow ever colder without your warm embrace.";

    // Write their first love letter
    writeLoveLetter(juliet, romeo, loveContent);

    // A moment of doubt creates a need for editing
    printf("\nIn despair, Romeo wishes to change his heart...\n");
    editLoveLetter(loveContent, "cold", "bright");
    
    // Write a new letter with the edited content
    printf("\nA new letter is crafted:\n");
    writeLoveLetter(juliet, romeo, loveContent);

    // Romeo decides to share his feelings with the world
    printf("\nIn his heart, he feels the need to share their beautiful secret...\n");
    shareSecret(loveContent);
    
    // A tragic twist - Juliet hears of the family's feud
    printf("\nA shadow looms over their love...\n");
    char tragedy[] = "But alas, the feud keeps us apart! A love so pure, yet so cursed.";
    strcat(loveContent, " ");
    strcat(loveContent, tragedy);

    // Final love letter, torn between hope and despair
    printf("\nA final plea:\n");
    writeLoveLetter(juliet, romeo, loveContent);

    // An echo of longing fills the air
    printf("\nA whispered echo remains...\n");
    char echo[256] = "In death, let love rise and unite us forever.";
    shareSecret(echo);
    
    // They pen the final note
    char finalContent[256];
    snprintf(finalContent, sizeof(finalContent), "%s\nLove conquers all, even in despair.", echo);
    
    // Final representation of their love
    printf("\nOne last time: The world's cruel hand shall not sever our bond!\n");
    writeLoveLetter(juliet, romeo, finalContent);

    return 0;
}