//Falcon2-11B DATASET v1.0 Category: Antivirus scanner ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int scan_file(const char *file) {
    FILE *fp;
    char buffer[256];
    int virus_found = 0;

    fp = fopen(file, "rb");
    if (fp == NULL) {
        return -1;
    }

    while (fgets(buffer, sizeof(buffer), fp)) {
        if (strstr(buffer, "<script>")) {
            printf("Virus Found! File: %s\n", file);
            virus_found = 1;
            break;
        }
    }

    fclose(fp);

    return virus_found;
}

int main() {
    const char *files[] = {
        "file1.html",
        "file2.txt",
        "file3.jpg"
    };

    int virus_count = 0;
    for (int i = 0; i < 3; i++) {
        int virus_in_file = scan_file(files[i]);
        if (virus_in_file == -1) {
            printf("Error opening file %s\n", files[i]);
        } else if (virus_in_file == 0) {
            printf("No virus found in %s\n", files[i]);
        } else {
            virus_count++;
        }
    }

    printf("Virus found in %d files\n", virus_count);

    return 0;
}