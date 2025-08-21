//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_KEY_LENGTH 64
#define MAX_VALUE_LENGTH 256

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Metadata;

void add_metadata(Metadata* metadata, char* key, char* value) {
    strncpy(metadata->key, key, MAX_KEY_LENGTH);
    strncpy(metadata->value, value, MAX_VALUE_LENGTH);
}

int main() {
    FILE* file;
    char line[MAX_LINE_LENGTH];
    Metadata metadata = { 0 };

    file = fopen("image.jpg", "r");
    if (file == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        char* key = strstr(line, "Exif:");
        if (key!= NULL) {
            char* value = strstr(line, ":");
            if (value!= NULL) {
                value += 2;
                int length = strlen(value) - 1;
                if (length > MAX_VALUE_LENGTH) {
                    length = MAX_VALUE_LENGTH;
                }
                add_metadata(&metadata, key, value);
            }
        }
    }

    fclose(file);

    printf("Metadata:\n");
    printf("---------\n");
    printf("Filename: image.jpg\n");
    printf("Exif:");
    for (int i = 0; i < metadata.key[0]; i++) {
        printf(" %s: %s", metadata.key[i], metadata.value[i]);
    }

    return 0;
}