//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_RECORDS 100
#define MAX_NAME_LEN 50
#define MAX_EMAIL_LEN 100

typedef struct {
    char name[MAX_NAME_LEN];
    char email[MAX_EMAIL_LEN];
    int age;
} User;

void generate_random_data(User* users, int count) {
    const char* names[] = {"Alice", "Bob", "Charlie", "David", "Eve", "Frank",
                           "Grace", "Heidi", "Ivan", "Judy", "Mallory", 
                           "Niaj", "Olivia", "Peggy", "Quincy"};
    const char* domains[] = {"example.com", "test.com", "sample.org", "demo.net"};

    srand(time(NULL));

    for (int i = 0; i < count; i++) {
        strcpy(users[i].name, names[rand() % (sizeof(names) / sizeof(names[0]))]);
        snprintf(users[i].email, MAX_EMAIL_LEN, "%s%d@%s", 
                 users[i].name, rand() % 100, 
                 domains[rand() % (sizeof(domains) / sizeof(domains[0]))]);
        users[i].age = rand() % 50 + 18; // Age range 18 to 67
    }
}

void print_users(User* users, int count) {
    printf("\n--- User Records ---\n");
    for (int i = 0; i < count; i++) {
        printf("Name: %s, Email: %s, Age: %d\n", users[i].name, users[i].email, users[i].age);
    }
}

int compare_by_age(const void* a, const void* b) {
    return ((User*)a)->age - ((User*)b)->age;
}

void sort_users(User* users, int count) {
    qsort(users, count, sizeof(User), compare_by_age);
}

void filterAdults(User* users, int count) {
    printf("\n--- Adult Users (18 and above) ---\n");
    for (int i = 0; i < count; i++) {
        if (users[i].age >= 18) {
            printf("Name: %s, Email: %s, Age: %d\n", users[i].name, users[i].email, users[i].age);
        }
    }
}

void save_users_to_file(const char* filename, User* users, int count) {
    FILE* fptr = fopen(filename, "w");
    if (fptr == NULL) {
        perror("Error opening file");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(fptr, "%s,%s,%d\n", users[i].name, users[i].email, users[i].age);
    }

    fclose(fptr);
    printf("\nUser data saved to %s\n", filename);
}

void read_users_from_file(const char* filename) {
    User users[MAX_RECORDS];
    int count = 0;
    FILE* fptr = fopen(filename, "r");
    if (fptr == NULL) {
        perror("Error reading file");
        return;
    }

    while (fscanf(fptr, "%49[^,],%99[^,],%d\n",
                  users[count].name,
                  users[count].email,
                  &users[count].age) == 3) {
        count++;
    }

    fclose(fptr);
    printf("\n--- Users read from file ---\n");
    print_users(users, count);
}

int main() {
    User users[MAX_RECORDS];

    int count = 10;
    generate_random_data(users, count);
    print_users(users, count);

    printf("\n--- Sorting users by age ---\n");
    sort_users(users, count);
    print_users(users, count);

    filterAdults(users, count);

    save_users_to_file("users.csv", users, count);
    read_users_from_file("users.csv");

    return 0;
}