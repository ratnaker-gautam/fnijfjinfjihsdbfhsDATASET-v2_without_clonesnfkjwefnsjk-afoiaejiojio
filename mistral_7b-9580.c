//MISTRAL-7B DATASET v1.0 Category: HTML beautifier ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LEN 1024
#define TAG_START '<'
#define TAG_END '>'
#define ATTR_START ' '
#define ATTR_EQUAL '='
#define QUOTE_START '"'
#define QUOTE_END '"'

void beautify_tag(char *tag, int *index) {
    int len = strlen(tag);
    int i;

    // Capitalize the first letter of the tag
    tag[0] = toupper(tag[0]);

    // Process attributes
    for (i = 1; i < len; i++) {
        if (tag[i] == TAG_START) {
            tag[i] = '\0';
            int attr_start_index = i;
            int attr_name_len = 0;

            // Extract attribute name
            while (tag[++i] != ATTR_EQUAL && i < len) {
                attr_name_len++;
            }

            // Copy attribute name to a temporary buffer
            char attr_name[MAX_LEN];
            strncpy(attr_name, tag + attr_start_index, attr_name_len);
            attr_name[attr_name_len] = '\0';

            // Process value of the attribute
            int attr_value_start_index = i + 1;
            int attr_value_len = 0;

            if (tag[i + 1] == QUOTE_START) {
                i++;

                // Extract attribute value
                while (tag[++i] != QUOTE_END && i < len) {
                    attr_value_len++;
                }

                // Copy attribute value to a temporary buffer
                char attr_value[MAX_LEN];
                strncpy(attr_value, tag + attr_value_start_index, attr_value_len);
                attr_value[attr_value_len] = '\0';

                // Print the attribute name and value
                printf("%s=\"%s\" ", attr_name, attr_value);

                // Update the index
                i += attr_value_len + 1;
            }

            // Reset the tag index
            *index = i - 1;
            break;
        }
    }
}

void process_line(char *line) {
    int index = 0;
    char tag[MAX_LEN];

    while (*line != '\0') {
        if (*line == '<') {
            int i = 0;
            strncpy(tag, line, MAX_LEN);
            tag[MAX_LEN - 1] = '\0';

            beautify_tag(tag, &index);
            printf("%s", tag);

            line += index + 1;
            index = 0;
        } else {
            putchar(*line);
            line++;
            index++;
        }
    }

    printf("\n");
}

int main(int argc, char *argv[]) {
    char input[MAX_LEN];
    FILE *file;

    if (argc != 2) {
        printf("Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    while (fgets(input, MAX_LEN, file) != NULL) {
        process_line(input);
    }

    fclose(file);

    return 0;
}