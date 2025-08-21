//MISTRAL-7B DATASET v1.0 Category: File handling ; Style: creative
#include <stdio.h>
#include <string.h>
#define MAX_CHAR 100

int main() {
    FILE *fp;
    char story[MAX_CHAR];
    char new_story[MAX_CHAR] = "Once upon a time in a land an enchanted forest, far away...";

    if((fp = fopen("creative.txt", "w+")) == NULL) {
        printf("Could not open the file.\n");
        return 1;
    }

    // Create the file and write the initial string
    if(fp != NULL) {
        fprintf(fp, "Once upon a time in a land far, far away...");
        fclose(fp);
    }

    // Open the file and read the contents into the array
    if((fp = fopen("creative.txt", "r")) != NULL) {
        fgets(story, sizeof(story), fp);
        fclose(fp);
    }

    // Print the first 20 characters of the string
    printf("%s\n", story);

    // Replace the old string with the new one
    strreplace(story, "far, far away", "an enchanted forest");

    // Open the file for writing
    if((fp = fopen("creative.txt", "w")) != NULL) {
        fprintf(fp, "%s", story);
        fclose(fp);
    }

    printf("The story has been updated.\n");

    return 0;
}

// Function to replace a substring in a string
void strreplace(char *str, const char *from, const char *to) {
    size_t len_from = strlen(from);
    size_t len_to = strlen(to);
    size_t pos = 0;

    while((pos = strcspn(str, from)) < strlen(str)) {
        strncpy(str + pos, to, len_to + 1);
        str -= len_from;
    }
}