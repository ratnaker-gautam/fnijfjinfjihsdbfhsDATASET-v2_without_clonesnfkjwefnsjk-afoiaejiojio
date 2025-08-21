//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>

#define MAX_PATH 1024
#define MAX_KEYWORDS 10
#define MAX_LINES 1000

void analyzeLogFile(const char *filePath, const char *keywords[], int keywordCount);
void searchInFile(FILE *file, const char *keywords[], int keywordCount);
void traverseDirectory(const char *dirPath, const char *keywords[], int keywordCount);
void printUsage();

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printUsage();
        return EXIT_FAILURE;
    }

    const char *dirPath = argv[1];
    const char **keywords = (const char **)malloc((argc - 2) * sizeof(char *));
    int keywordCount = argc - 2;

    for (int i = 0; i < keywordCount; i++) {
        keywords[i] = argv[i + 2];
    }

    traverseDirectory(dirPath, keywords, keywordCount);

    free(keywords);
    return EXIT_SUCCESS;
}

void printUsage() {
    printf("Usage: log_analyzer <directory_path> <keyword_1> <keyword_2> ... <keyword_n>\n");
}

void traverseDirectory(const char *dirPath, const char *keywords[], int keywordCount) {
    struct dirent *entry;
    DIR *dp = opendir(dirPath);
    
    if (!dp) {
        perror("opendir");
        return;
    }

    while ((entry = readdir(dp))) {
        if (entry->d_type == DT_DIR) {
            if (strcmp(entry->d_name, ".") != 0 && strcmp(entry->d_name, "..") != 0) {
                char newDirPath[MAX_PATH];
                snprintf(newDirPath, sizeof(newDirPath), "%s/%s", dirPath, entry->d_name);
                traverseDirectory(newDirPath, keywords, keywordCount);
            }
        } else if (entry->d_type == DT_REG) {
            char filePath[MAX_PATH];
            snprintf(filePath, sizeof(filePath), "%s/%s", dirPath, entry->d_name);
            analyzeLogFile(filePath, keywords, keywordCount);
        }
    }

    closedir(dp);
}

void analyzeLogFile(const char *filePath, const char *keywords[], int keywordCount) {
    FILE *file = fopen(filePath, "r");
    if (!file) {
        perror("fopen");
        return;
    }

    printf("Analyzing file: %s\n", filePath);
    searchInFile(file, keywords, keywordCount);
    fclose(file);
}

void searchInFile(FILE *file, const char *keywords[], int keywordCount) {
    char line[MAX_LINES];
    int occurrences[MAX_KEYWORDS] = {0};

    while (fgets(line, sizeof(line), file)) {
        for (int i = 0; i < keywordCount; i++) {
            if (strstr(line, keywords[i])) {
                occurrences[i]++;
            }
        }
    }

    for (int i = 0; i < keywordCount; i++) {
        if (occurrences[i] > 0) {
            printf("Keyword '%s' found %d times.\n", keywords[i], occurrences[i]);
        }
    }
}