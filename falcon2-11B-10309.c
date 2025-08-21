//Falcon2-11B DATASET v1.0 Category: Database simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 100
#define MAX_ADDRESS_LEN 100
#define MAX_PHONE_LEN 15
#define MAX_EMAIL_LEN 100

typedef struct {
    char name[MAX_NAME_LEN];
    char address[MAX_ADDRESS_LEN];
    char phone[MAX_PHONE_LEN];
    char email[MAX_EMAIL_LEN];
} Record;

Record records[100]; // array to store 100 records
int num_records = 0; // number of records currently stored

void add_record(const char *name, const char *address, const char *phone, const char *email) {
    Record new_record;
    strncpy(new_record.name, name, MAX_NAME_LEN);
    strncpy(new_record.address, address, MAX_ADDRESS_LEN);
    strncpy(new_record.phone, phone, MAX_PHONE_LEN);
    strncpy(new_record.email, email, MAX_EMAIL_LEN);
    records[num_records++] = new_record;
}

void remove_record(int index) {
    for (int i = index; i < num_records - 1; i++) {
        records[i] = records[i + 1];
    }
    num_records--;
}

void display_records() {
    for (int i = 0; i < num_records; i++) {
        printf("Name: %s\n", records[i].name);
        printf("Address: %s\n", records[i].address);
        printf("Phone: %s\n", records[i].phone);
        printf("Email: %s\n", records[i].email);
        printf("\n");
    }
}

int main() {
    add_record("John Doe", "123 Main St", "555-1234", "johndoe@example.com");
    add_record("Jane Smith", "456 Elm St", "555-5678", "janesmith@example.com");
    display_records();
    remove_record(1);
    display_records();

    return 0;
}