//MISTRAL-7B DATASET v1.0 Category: Spam Detection System ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define TABLE_SIZE 10000

typedef struct {
    char *email;
    int count;
} HashTableEntry;

unsigned long hash(const char *str, unsigned long table_size) {
    unsigned long hash = 5381;
    int c;

    while ((c = *str++))
        hash = ((hash << 5) + hash) + c; /* hash * 33 + c */

    return hash % table_size;
}

HashTableEntry *create_table() {
    HashTableEntry *table = calloc(TABLE_SIZE, sizeof(HashTableEntry));
    if (!table) {
        perror("calloc");
        exit(EXIT_FAILURE);
    }

    return table;
}

void destroy_table(HashTableEntry *table) {
    for (int i = 0; i < TABLE_SIZE; ++i) {
        if (table[i].email)
            free(table[i].email);
    }

    free(table);
}

void add_email(HashTableEntry *table, const char *email) {
    unsigned long index = hash(email, TABLE_SIZE);

    if (!table[index].email) {
        size_t len = strlen(email) + 1;
        table[index].email = malloc(len);
        strcpy(table[index].email, email);
        table[index].count = 1;
    } else {
        ++table[index].count;
    }
}

bool check_email(const HashTableEntry *table, const char *email) {
    unsigned long index = hash(email, TABLE_SIZE);

    if (!table[index].email)
        return false;

    if (strcmp(email, table[index].email) == 0) {
        if (table[index].count > 1)
            return true;
    }

    return false;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s file\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    FILE *fp = fopen(argv[1], "r");
    if (!fp) {
        perror("fopen");
        exit(EXIT_FAILURE);
    }

    HashTableEntry *table = create_table();

    char line[1024];
    while (fgets(line, sizeof(line), fp)) {
        char *email_start = strchr(line, '<');
        char *email_end = strchr(email_start, '>');

        if (!email_start || !email_end)
            continue;

        size_t email_len = email_end - email_start + 1;
        char *email = malloc(email_len);
        strncpy(email, email_start + 1, email_len);
        email[email_len - 1] = '\0';

        add_email(table, email);
        free(email);
    }

    fclose(fp);

    char query[1024];
    while (fgets(query, sizeof(query), stdin)) {
        if (strlen(query) < 2 || query[0] == '<' || query[strlen(query) - 1] == '>')
            continue;

        if (check_email(table, query))
            printf("Spam detected: %s\n", query);
    }

    destroy_table(table);

    return EXIT_SUCCESS;
}