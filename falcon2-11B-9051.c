//Falcon2-11B DATASET v1.0 Category: File system simulation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char filename[100];
    char content[10000];
    int size;
} File;

int main() {
    File files[10];
    int numFiles = 0;

    printf("Enter the number of files: ");
    scanf("%d", &numFiles);

    for (int i = 0; i < numFiles; i++) {
        printf("Enter filename %d: ", i+1);
        scanf("%s", files[i].filename);
        printf("Enter content: ");
        fgets(files[i].content, sizeof(files[i].content), stdin);
        files[i].size = strlen(files[i].content);
    }

    printf("Enter search string: ");
    char searchString[100];
    scanf("%s", searchString);

    int numReplacements = 0;
    for (int i = 0; i < numFiles; i++) {
        if (strstr(files[i].content, searchString)) {
            int startIndex = files[i].content - (strstr(files[i].content, searchString) - files[i].content);
            int endIndex = startIndex + strlen(searchString);
            char* newContent = malloc(sizeof(char) * (endIndex - startIndex + 1));
            strncpy(newContent, files[i].content + startIndex, endIndex - startIndex);
            newContent[endIndex - startIndex] = '\0';
            strncpy(files[i].content, newContent, endIndex - startIndex + 1);
            files[i].size -= (strlen(searchString) - 1);
            numReplacements++;
        }
    }

    printf("Number of replacements: %d\n", numReplacements);
    for (int i = 0; i < numFiles; i++) {
        printf("%s\n", files[i].filename);
        printf("%s\n", files[i].content);
    }

    return 0;
}