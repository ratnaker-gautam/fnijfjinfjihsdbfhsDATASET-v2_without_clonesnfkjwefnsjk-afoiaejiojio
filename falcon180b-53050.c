//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

struct node {
    char data[MAX_SIZE];
    int freq;
    struct node *next;
};

struct node *hash_table[26];

void init() {
    int i;
    for (i = 0; i < 26; i++) {
        hash_table[i] = NULL;
    }
}

int hash(char key) {
    return key % 26;
}

void insert(char key, int freq) {
    int index = hash(key);
    struct node *newnode = (struct node *) malloc(sizeof(struct node));
    strcpy(newnode->data, key);
    newnode->freq = freq;
    newnode->next = hash_table[index];
    hash_table[index] = newnode;
}

void display() {
    int i;
    for (i = 0; i < 26; i++) {
        struct node *temp = hash_table[i];
        while (temp!= NULL) {
            printf("Key: %s, Frequency: %d\n", temp->data, temp->freq);
            temp = temp->next;
        }
    }
}

void search(char key) {
    int index = hash(key);
    struct node *temp = hash_table[index];
    while (temp!= NULL) {
        if (strcmp(temp->data, key) == 0) {
            printf("Key: %s, Frequency: %d\n", temp->data, temp->freq);
            break;
        }
        temp = temp->next;
    }
}

int main() {
    init();
    insert("apple", 3);
    insert("banana", 2);
    insert("cherry", 1);
    insert("date", 2);
    insert("elderberry", 1);
    insert("fig", 1);
    insert("grape", 2);
    insert("honeydew", 1);
    insert("kiwi", 2);
    insert("lemon", 2);
    insert("mango", 1);
    insert("nectarine", 1);
    insert("orange", 2);
    insert("pear", 1);
    insert("quince", 1);
    insert("raspberry", 2);
    insert("strawberry", 2);
    insert("tangerine", 1);
    insert("ugli", 1);
    insert("watermelon", 2);
    insert("xylophone", 1);
    insert("yellow", 2);
    insert("zebra", 1);
    display();
    search("banana");
    search("orange");
    search("watermelon");
    return 0;
}