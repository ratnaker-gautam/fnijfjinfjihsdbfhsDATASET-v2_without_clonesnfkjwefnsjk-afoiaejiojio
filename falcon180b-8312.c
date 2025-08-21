//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of metadata fields to extract
#define MAX_FIELDS 10

// Define the structure for each metadata field
typedef struct {
    char* name;
    char* value;
} MetadataField;

// Extract metadata fields from a file
int extractMetadata(char* filePath, MetadataField* fields, int maxFields) {
    FILE* file = fopen(filePath, "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", filePath);
        return -1;
    }

    int numFields = 0;
    char line[1024];
    while (fgets(line, sizeof(line), file)!= NULL) {
        // Look for metadata fields in the current line
        char* name = strstr(line, "name=");
        char* value = strstr(line, "value=");
        if (name!= NULL && value!= NULL) {
            // Extract the name and value of the field
            int nameLen = strlen(name);
            int valueLen = strlen(value);
            char* fieldName = malloc(nameLen + 1);
            char* fieldValue = malloc(valueLen + 1);
            strncpy(fieldName, name + 6, nameLen - 6);
            strncpy(fieldValue, value + 7, valueLen - 7);
            fieldName[nameLen - 6] = '\0';
            fieldValue[valueLen - 7] = '\0';

            // Add the field to the list of fields
            if (numFields < maxFields) {
                fields[numFields].name = fieldName;
                fields[numFields].value = fieldValue;
                numFields++;
            } else {
                printf("Reached maximum number of fields: %d\n", MAX_FIELDS);
            }
        }
    }

    fclose(file);
    return numFields;
}

// Print the extracted metadata fields
void printMetadata(MetadataField* fields, int numFields) {
    printf("Metadata:\n");
    for (int i = 0; i < numFields; i++) {
        printf("%s: %s\n", fields[i].name, fields[i].value);
    }
}

// Main function
int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s <file_path>\n", argv[0]);
        return -1;
    }

    char* filePath = argv[1];
    MetadataField fields[MAX_FIELDS];
    int numFields = extractMetadata(filePath, fields, MAX_FIELDS);
    if (numFields > 0) {
        printMetadata(fields, numFields);
    }

    return 0;
}