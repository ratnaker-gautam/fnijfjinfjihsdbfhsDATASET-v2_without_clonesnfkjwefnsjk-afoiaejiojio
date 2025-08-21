//Falcon-180B DATASET v1.0 Category: Database querying ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_SIZE 1024
#define MAX_TOKENS 100

char *token_buffer[MAX_TOKENS];
int num_tokens;

void tokenize(char *line) {
    char *token;
    int i = 0;

    num_tokens = 0;
    token = strtok(line, " ");

    while (token!= NULL && num_tokens < MAX_TOKENS) {
        token_buffer[num_tokens++] = token;
        token = strtok(NULL, " ");
    }
}

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[MAX_LINE_SIZE];
    char *query_file = "query.txt";
    char *database_file = "database.txt";
    char *delimiter = ",";

    fp = fopen(query_file, "r");

    if (fp == NULL) {
        printf("Error opening query file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_SIZE, fp)!= NULL) {
        tokenize(line);

        if (num_tokens >= 3) {
            char *column_name = token_buffer[1];
            char *operator = token_buffer[2];
            char *value = token_buffer[3];

            char where_clause[MAX_LINE_SIZE];
            sprintf(where_clause, " WHERE %s %s '%s'", column_name, operator, value);

            char query[MAX_LINE_SIZE];
            sprintf(query, "SELECT * FROM %s %s", database_file, where_clause);

            printf("%s\n", query);
        }
    }

    fclose(fp);

    return 0;
}