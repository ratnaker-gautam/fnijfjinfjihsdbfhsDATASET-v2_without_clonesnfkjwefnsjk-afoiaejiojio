//GEMINI-pro DATASET v1.0 Category: System boot optimizer ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <unistd.h>

struct boot_entry {
    char *name;
    char *path;
    int priority;
};

struct boot_entry *boot_entries;
int num_boot_entries;

int compare_boot_entries(const void *a, const void *b) {
    const struct boot_entry *entry1 = a;
    const struct boot_entry *entry2 = b;

    return entry1->priority - entry2->priority;
}

void load_boot_entries() {
    FILE *fp;
    char line[1024];
    char *name, *path, *priority;
    int i;

    fp = fopen("/boot/config.txt", "r");
    if (fp == NULL) {
        perror("fopen");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp) != NULL) {
        // Ignore comments
        if (line[0] == '#') {
            continue;
        }

        name = strtok(line, " ");
        path = strtok(NULL, " ");
        priority = strtok(NULL, " ");

        if (name == NULL || path == NULL || priority == NULL) {
            fprintf(stderr, "Invalid boot config line: %s\n", line);
            continue;
        }

        i = num_boot_entries++;
        boot_entries = realloc(boot_entries, sizeof(struct boot_entry) * num_boot_entries);
        boot_entries[i].name = strdup(name);
        boot_entries[i].path = strdup(path);
        boot_entries[i].priority = atoi(priority);
    }

    fclose(fp);
}

void free_boot_entries() {
    int i;

    for (i = 0; i < num_boot_entries; i++) {
        free(boot_entries[i].name);
        free(boot_entries[i].path);
    }

    free(boot_entries);
}

void run_boot_entry(struct boot_entry *entry) {
    struct stat buf;

    if (stat(entry->path, &buf) != 0) {
        perror("stat");
        return;
    }

    if (!S_ISREG(buf.st_mode)) {
        fprintf(stderr, "%s is not a regular file\n", entry->path);
        return;
    }

    if (fork() == 0) {
        execlp(entry->path, entry->path, NULL);
        perror("execlp");
        exit(1);
    }

    wait(NULL);
}

int main() {
    int i;

    load_boot_entries();

    qsort(boot_entries, num_boot_entries, sizeof(struct boot_entry), compare_boot_entries);

    for (i = 0; i < num_boot_entries; i++) {
        run_boot_entry(&boot_entries[i]);
    }

    free_boot_entries();

    return 0;
}