//GEMINI-pro DATASET v1.0 Category: Antivirus scanner ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIGS 100
#define MAX_SIG_LEN 1024

struct signature {
    char *name;
    char *pattern;
    int len;
};

struct sig_database {
    struct signature *sigs[MAX_SIGS];
    int num_sigs;
};

// Load the signature database from a file.
int load_signatures(struct sig_database *db, char *filename) {
    FILE *f = fopen(filename, "r");
    if (f == NULL) {
        return -1;
    }

    char line[1024];
    while (fgets(line, sizeof(line), f)) {
        char *name = strtok(line, ":");
        char *pattern = strtok(NULL, "\n");

        if (name == NULL || pattern == NULL) {
            continue;
        }

        struct signature *sig = malloc(sizeof(struct signature));
        sig->name = strdup(name);
        sig->pattern = strdup(pattern);
        sig->len = strlen(pattern);

        db->sigs[db->num_sigs++] = sig;
    }

    fclose(f);

    return 0;
}

// Free the memory allocated for the signature database.
void free_signatures(struct sig_database *db) {
    for (int i = 0; i < db->num_sigs; i++) {
        free(db->sigs[i]->name);
        free(db->sigs[i]->pattern);
        free(db->sigs[i]);
    }
}

// Scan a file for viruses.
int scan_file(struct sig_database *db, char *filename) {
    FILE *f = fopen(filename, "rb");
    if (f == NULL) {
        return -1;
    }

    char buffer[1024];
    while (fread(buffer, 1, sizeof(buffer), f)) {
        for (int i = 0; i < db->num_sigs; i++) {
            struct signature *sig = db->sigs[i];
            if (strstr(buffer, sig->pattern)) {
                fclose(f);
                return 1;
            }
        }
    }

    fclose(f);

    return 0;
}

int main(int argc, char **argv) {
    if (argc < 3) {
        printf("Usage: %s <signature file> <file to scan>\n", argv[0]);
        return 1;
    }

    struct sig_database db;
    db.num_sigs = 0;
    if (load_signatures(&db, argv[1]) != 0) {
        printf("Error loading signature database.\n");
        return 1;
    }

    int result = scan_file(&db, argv[2]);
    if (result == 1) {
        printf("File is infected.\n");
    } else if (result == -1) {
        printf("Error scanning file.\n");
    } else {
        printf("File is clean.\n");
    }

    free_signatures(&db);

    return 0;
}