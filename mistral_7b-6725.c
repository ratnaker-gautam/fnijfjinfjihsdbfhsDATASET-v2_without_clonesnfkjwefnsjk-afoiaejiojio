//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LEN 1024

void transform_line(char *line) {
    int i, j;
    char temp;

    // Capitalize first letter
    if (line[0] != '\0') {
        line[0] = toupper(line[0]);
    }

    // Swap case for every character except the first one
    for (i = 1; line[i] != '\0'; i++) {
        if (isalpha(line[i])) {
            temp = line[i];
            line[i] = line[i - 1];
            line[i - 1] = temp;
        }
    }

    // Reverse the line
    for (i = 0, j = strlen(line) - 1; i < strlen(line) / 2; i++, j--) {
        temp = line[i];
        line[i] = line[j];
        line[j] = temp;
    }

    // Add some randomness by flipping a coin (simulated using rand())
    for (i = 0; line[i] != '\0'; i++) {
        if (rand() % 2 == 0) {
            line[i] = toupper(line[i]);
        } else {
            line[i] = tolower(line[i]);
        }
    }
}

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_LEN];

    if (argc != 2) {
        printf("Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");

    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    while (fgets(line, MAX_LEN, file) != NULL) {
        transform_line(line);
        printf("%s", line);
    }

    fclose(file);

    return 0;
}