//Falcon2-11B DATASET v1.0 Category: Data recovery tool ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME_LENGTH 100

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    char filename[MAX_FILE_NAME_LENGTH];
    strcpy(filename, argv[1]);

    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file '%s'\n", filename);
        return 1;
    }

    int bufferSize = 4096;
    char buffer[bufferSize];
    int bytesRead;
    int lineNumber = 0;
    char line[bufferSize];

    while ((bytesRead = fread(buffer, sizeof(char), bufferSize, file))!= 0) {
        if (bytesRead == 0) {
            printf("End of file reached\n");
            break;
        }

        int lineLength = strlen(buffer);
        if (lineLength > 0 && buffer[lineLength - 1] == '\n') {
            buffer[lineLength - 1] = '\0';
        }

        for (int i = 0; i < bytesRead; i++) {
            if (buffer[i] == '\n') {
                line[lineNumber++] = '\0';
                lineNumber = 0;
                printf("%d: %s\n", lineNumber, line);
                memset(line, 0, sizeof(line));
            } else {
                line[lineNumber++] = buffer[i];
            }
        }
    }

    fclose(file);

    return 0;
}