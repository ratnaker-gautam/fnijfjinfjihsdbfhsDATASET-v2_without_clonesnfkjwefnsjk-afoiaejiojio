//MISTRAL-7B DATASET v1.0 Category: File handling ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define LINE_MAX 1024
#define FILE_COUNT "vowels_consonants_count.txt"
#define FILE_VOWELS "vowels_lines.txt"
#define FILE_CONSONANTS "consonants_lines.txt"

void readFileAndProcess(FILE *inputFile) {
    char line[LINE_MAX];
    char *linePtr;
    int vowelsCount = 0, consonantsCount = 0;
    int isVowel;

    while (fgets(line, sizeof(line), inputFile)) {
        linePtr = line;
        for (int i = 0; i < strlen(linePtr); i++) {
            isVowel = isalpha(linePtr[i]) ? (tolower(linePtr[i]) >= 'a' && tolower(linePtr[i]) <= 'z' && (tolower(linePtr[i]) == 'a' || tolower(linePtr[i]) == 'e' || tolower(linePtr[i]) == 'i' || tolower(linePtr[i]) == 'o' || tolower(linePtr[i]) == 'u')) : 0;
            if (isVowel) {
                vowelsCount++;
            } else {
                consonantsCount++;
            }
        }
        FILE *countFile = fopen(FILE_COUNT, "a");
        fprintf(countFile, "%d,%d,%s\n", vowelsCount, consonantsCount, line);
        fclose(countFile);

        vowelsCount = 0;
        consonantsCount = 0;

        if (vowelsCount > consonantsCount) {
            FILE *vowelsFile = fopen(FILE_VOWELS, "a");
            fprintf(vowelsFile, "%s\n", line);
            fclose(vowelsFile);
        } else if (consonantsCount > vowelsCount) {
            FILE *consonantsFile = fopen(FILE_CONSONANTS, "a");
            fprintf(consonantsFile, "%s\n", line);
            fclose(consonantsFile);
        }
    }
}

int main(int argc, char *argv[]) {
    FILE *inputFile = fopen(argv[1], "r");
    if (inputFile == NULL) {
        perror("Error opening input file.");
        return 1;
    }

    readFileAndProcess(inputFile);
    fclose(inputFile);

    return 0;
}