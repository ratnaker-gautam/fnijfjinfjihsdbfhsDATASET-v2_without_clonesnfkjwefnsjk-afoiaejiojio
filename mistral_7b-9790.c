//MISTRAL-7B DATASET v1.0 Category: Metadata Extractor ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <alloca.h>

typedef struct {
    char name[64];
    char value[256];
} MetaData;

bool extract_metadata(const char *buffer, size_t size, MetaData *metadata) {
    size_t pos = 0;
    bool ret = false;

    while (pos < size) {
        size_t len = strcspn(buffer + pos, ":\r\n");
        if (len > 0 && len < size) {
            strncpy(metadata->name, buffer + pos, len);
            metadata->name[len] = '\0';
            pos += len + 1; // skip ':' and space or '\r\n'

            size_t value_len = strcspn(buffer + pos, "\r\n");
            if (value_len > 0) {
                len = sizeof(metadata->value) - 1;
                strncpy(metadata->value, buffer + pos, len < value_len ? len : value_len);
                metadata->value[value_len] = '\0';
                pos += value_len + 1; // skip '\r\n'
                ret = true;
            }
        }
        if (ret) break;
    }

    return ret;
}

int main() {
    const char *buffer = "Content-Type: text/plain\r\n"
                         "X-Custom-Header: value1\r\n"
                         "Content-Length: 10\r\n\r\n";

    MetaData metadata;
    size_t buffer_size = strlen(buffer);

    while (extract_metadata(buffer, buffer_size, &metadata)) {
        printf("%s: %s\n", metadata.name, metadata.value);
        memset(&metadata, 0, sizeof(MetaData));
    }

    return 0;
}