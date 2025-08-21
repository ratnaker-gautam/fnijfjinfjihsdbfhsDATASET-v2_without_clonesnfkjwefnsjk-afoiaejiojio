//MISTRAL-7B DATASET v1.0 Category: Metadata Extractor ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#pragma pack(push, 1)

typedef struct {
    char sender[50];
    char receiver[50];
    char message[200];
    int length;
} love_letter;

#pragma pack(pop)

int main() {
    FILE *file;
    char buffer[1024];
    size_t bytes_read;
    love_letter letter;

    file = fopen("letter.txt", "rb");

    if (file == NULL) {
        printf("Could not open file 'letter.txt'\n");
        return 1;
    }

    // Read the file into the buffer
    bytes_read = fread(buffer, sizeof(char), sizeof(buffer), file);

    if (bytes_read <= 0) {
        printf("Error reading file 'letter.txt'\n");
        fclose(file);
        return 1;
    }

    // Parse the buffer for 'love_letter' metadata
    if (sscanf((char *)buffer, "%s %s %s %d %*[^\n]%*c", letter.sender, letter.receiver, letter.message, &letter.length) != 4) {
        printf("Invalid metadata format in 'letter.txt'\n");
        fclose(file);
        return 1;
    }

    // Display the contents of the 'love_letter' metadata on the console
    printf("Sender: %s\n", letter.sender);
    printf("Receiver: %s\n", letter.receiver);
    printf("Message: %s\n", letter.message);
    printf("Length: %d\n", letter.length);

    fclose(file);

    return 0;
}