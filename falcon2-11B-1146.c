//Falcon2-11B DATASET v1.0 Category: Antivirus scanner ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const char* virus_signatures[] = {
    "Virus1",
    "Virus2",
    "Virus3",
    "Virus4",
    "Virus5",
    "Virus6",
    "Virus7",
    "Virus8",
    "Virus9",
    "Virus10",
};

int scan_file(const char* filename) {
    FILE* file = fopen(filename, "rb");
    if (file == NULL) {
        perror("Failed to open file");
        return -1;
    }

    int virus_count = 0;
    char buffer[1024];
    while (fread(buffer, 1, sizeof(buffer), file) > 0) {
        for (int i = 0; i < 10; i++) {
            if (strstr(buffer, virus_signatures[i])) {
                virus_count++;
                break;
            }
        }
    }

    fclose(file);
    return virus_count;
}

int main(int argc, char* argv[]) {
    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        return 1;
    }

    int virus_count = scan_file(argv[1]);
    if (virus_count > 0) {
        printf("File is infected with %d viruses.\n", virus_count);
    } else {
        printf("File is clean.\n");
    }

    return 0;
}