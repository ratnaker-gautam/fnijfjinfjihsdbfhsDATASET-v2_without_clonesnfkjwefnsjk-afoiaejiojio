//MISTRAL-7B DATASET v1.0 Category: Data mining ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_INTEGER_COUNT 100

int main() {
    FILE *file;
    int numbers[MAX_INTEGER_COUNT];
    int count = 0;

    file = fopen("data.txt", "r");

    if (file == NULL) {
        printf("Error: Unable to open file.\n");
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    char *token;

    while (fgets(line, MAX_LINE_LENGTH, file) != NULL) {
        token = strtok(line, " ");
        while (token != NULL) {
            if (count >= MAX_INTEGER_COUNT) {
                printf("Error: Reached maximum integer count.\n");
                break;
            }
            numbers[count] = atoi(token);
            count++;
            token = strtok(NULL, " ");
        }
    }

    if (feof(file)) {
        printf("End of file reached.\n");
    } else {
        fclose(file);
        printf("Error: Unexpected end of file.\n");
        return 1;
    }

    fclose(file);

    printf("Sums of consecutive pairs:\n");
    for (int i = 0; i < count - 1; i++) {
        printf("%d + %d = %d\n", numbers[i], numbers[i + 1], numbers[i] + numbers[i + 1]);
    }

    return 0;
}