//Falcon2-11B DATASET v1.0 Category: Data mining ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

int main() {
    int i, j;
    int data[MAX_SIZE];
    int count = 0;

    // Read data from file
    FILE *fp = fopen("data.txt", "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    char line[MAX_SIZE];
    while (fgets(line, MAX_SIZE, fp)) {
        char *token = strtok(line, " ");
        while (token!= NULL) {
            data[count] = atoi(token);
            count++;
            token = strtok(NULL, " ");
        }
    }

    fclose(fp);

    // Sort data in ascending order
    for (i = 0; i < count - 1; i++) {
        for (j = i + 1; j < count; j++) {
            if (data[i] > data[j]) {
                int temp = data[i];
                data[i] = data[j];
                data[j] = temp;
            }
        }
    }

    // Print sorted data
    printf("Sorted data:\n");
    for (i = 0; i < count; i++) {
        printf("%d ", data[i]);
    }
    printf("\n");

    return 0;
}