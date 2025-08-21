//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LEN 100
#define MAX_VAL_LEN 200
#define MAX_REC_NUM 1000000
#define MAX_INDEX_NUM 100

typedef struct {
    char key[MAX_KEY_LEN];
    char val[MAX_VAL_LEN];
    int rec_num;
} Record;

typedef struct {
    char index_name[MAX_KEY_LEN];
    int index_num;
    int num_recs;
} Index;

Record records[MAX_REC_NUM];
Index indexes[MAX_INDEX_NUM];

int rec_num = 0;
int index_num = 0;

void init_index(char* index_name) {
    Index* index = &indexes[index_num];
    strcpy(index->index_name, index_name);
    index->index_num = index_num;
    index->num_recs = 0;
    index_num++;
}

void add_record(char* key, char* val) {
    Record* rec = &records[rec_num];
    strcpy(rec->key, key);
    strcpy(rec->val, val);
    rec->rec_num = rec_num;
    rec_num++;
}

void print_index(int index_num) {
    Index* index = &indexes[index_num];
    printf("Index: %s\n", index->index_name);
    printf("Num Records: %d\n", index->num_recs);
}

void print_record(int rec_num) {
    Record* rec = &records[rec_num];
    printf("Record %d:\n", rec_num);
    printf("Key: %s\n", rec->key);
    printf("Val: %s\n", rec->val);
}

int main() {
    init_index("Name");
    init_index("Age");
    init_index("City");

    add_record("John", "25");
    add_record("Jane", "30");
    add_record("Doe", "20");
    add_record("Smith", "40");
    add_record("Doe", "30");

    print_index(0);
    print_index(1);
    print_index(2);

    printf("\n");
    printf("Records:\n");
    for (int i = 0; i < rec_num; i++) {
        print_record(i);
    }

    return 0;
}