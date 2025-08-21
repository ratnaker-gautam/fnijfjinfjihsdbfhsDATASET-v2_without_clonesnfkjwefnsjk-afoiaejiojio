//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: medieval
#include <stdio.h>

int main() {

    // Step 1: Define the metadata to extract
    char *metadata_keys[] = {
        "Title",
        "Author",
        "Date",
        "Genre",
        "Length",
        "Format",
        "Resolution",
        "Bitrate",
        "Encoder",
        "Channels",
        "Sample Rate",
        "Album",
        "Track Number",
        "Artist",
        "Composer",
        "Copyright",
        "Description",
        "Comments"
    };

    // Step 2: Define the number of metadata keys
    int num_metadata_keys = sizeof(metadata_keys) / sizeof(char *);

    // Step 3: Open the file for reading
    FILE *input_file = fopen("input.file", "rb");

    if (input_file == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    // Step 4: Read the metadata from the file
    for (int i = 0; i < num_metadata_keys; i++) {
        char metadata_value[256];
        sprintf(metadata_value, "metadata_%s", metadata_keys[i]);
        char *metadata_ptr = strstr(input_file, metadata_value);

        if (metadata_ptr!= NULL) {
            metadata_ptr += strlen(metadata_value);

            if (*metadata_ptr == ':') {
                metadata_ptr++;

                char *end_ptr = strchr(metadata_ptr, '\n');
                if (end_ptr == NULL) {
                    end_ptr = strchr(metadata_ptr, '\r');
                }

                if (end_ptr!= NULL) {
                    *end_ptr = '\0';
                }

                printf("%s: %s\n", metadata_keys[i], metadata_ptr);
            }
        }
    }

    // Step 5: Close the file
    fclose(input_file);

    return 0;
}