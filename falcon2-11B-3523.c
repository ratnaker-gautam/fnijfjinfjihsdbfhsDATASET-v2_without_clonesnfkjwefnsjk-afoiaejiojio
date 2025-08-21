//Falcon2-11B DATASET v1.0 Category: Stock market tracker ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_COMPANIES 100
#define MAX_SHARES 1000
#define MAX_PRICE 10000
#define MAX_VOLUME 1000

typedef struct company {
    char name[50];
    int shares;
    int price;
    int volume;
} company;

company companies[MAX_COMPANIES];
int numCompanies = 0;

void addCompany(char *name, int shares, int price, int volume) {
    company c;
    strcpy(c.name, name);
    c.shares = shares;
    c.price = price;
    c.volume = volume;
    companies[numCompanies++] = c;
}

void printCompanies() {
    for (int i = 0; i < numCompanies; i++) {
        printf("%s - %d shares @ $%.2f\n", companies[i].name, companies[i].shares, companies[i].price);
    }
}

int main() {
    srand(time(NULL));
    int choice;
    do {
        printf("1. Add Company\n2. View Companies\n3. Quit\n");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                char name[50];
                int shares = rand() % 1000 + 1;
                int price = rand() % 10000 + 1;
                int volume = rand() % 1000 + 1;
                printf("Enter company name: ");
                scanf("%s", name);
                addCompany(name, shares, price, volume);
                break;
            case 2:
                printCompanies();
                break;
            case 3:
                printf("Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice!= 3);
    return 0;
}