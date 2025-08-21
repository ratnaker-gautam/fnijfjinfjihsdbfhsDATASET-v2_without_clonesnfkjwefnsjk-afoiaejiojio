//MISTRAL-7B DATASET v1.0 Category: Metadata Extractor ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#pragma once

#if defined(__GNUC__) || defined(__clang__)
#define STRINGIZE_N(x) #x
#define STRINGIZE(x) STRINGIZE_N(x)
#else
#define STRINGIZE(x) #x
#endif

#ifdef __cplusplus
extern "C" {
#endif

    // Custom metadata extractor for a simple struct
    typedef struct _MY_STRUCT {
        int id;
        char name[32];
        float value;
    } MY_STRUCT;

    // Custom metadata extractor function
    void MY_METADATA_EXTRACTOR(void* pData, size_t size, void(*func)(const char*, void*)) {
        MY_STRUCT* pMyStruct = (MY_STRUCT*)pData;
        const char* metadataKeys[] = {
            STRINGIZE("ID"),
            STRINGIZE("Name"),
            STRINGIZE("Value")
        };

        for (size_t i = 0; i < 3; i++) {
            if (pData && size > 0 && func) {
                switch (i) {
                    case 0:
                        func(STRINGIZE("ID"), &pMyStruct->id);
                        break;
                    case 1:
                        func(STRINGIZE("Name"), pMyStruct->name);
                        size_t nameLength = strlen(pMyStruct->name) + 1;
                        func(STRINGIZE("NameSize"), &nameLength);
                        break;
                    case 2:
                        func(STRINGIZE("Value"), &pMyStruct->value);
                        break;
                    default:
                        break;
                }
            }
            size_t currentOffset = ((char*)pData - (char*)&pMyStruct) + sizeof(MY_STRUCT) + i * sizeof(void*);
            func(STRINGIZE("Offset"), &currentOffset);
        }
    }

#ifdef __cplusplus
}
#endif

// Test function to print metadata
void MY_METADATA_PRINTER(const char* key, void* pData) {
    printf("%s: ", key);
    if (key[0] == 'I') {
        printf("%d\n", *(int*)pData);
    } else if (key[0] == 'N') {
        printf("%s\n", (char*)pData);
    } else if (key[0] == 'F') {
        printf("%.2f\n", *(float*)pData);
    } else if (key[0] == 'S' && key[1] != '\0') {
        size_t size = *(size_t*)pData;
        printf("%.*s\n", (int)size, (char*)pData + sizeof(size_t));
    } else {
        printf("Unknown type: %s\n", key);
    }
}

int main() {
    MY_STRUCT myStruct = { .id = 1, .name = "John Doe", .value = 3.14 };
    size_t sizeOfMyStruct = sizeof(MY_STRUCT);

    printf("Struct size: %ld bytes\n", sizeOfMyStruct);

    void(*metadataExtractor)(void*, size_t, void(*)(const char*, void*)) = MY_METADATA_EXTRACTOR;
    metadataExtractor(&myStruct, sizeOfMyStruct, MY_METADATA_PRINTER);

    return 0;
}