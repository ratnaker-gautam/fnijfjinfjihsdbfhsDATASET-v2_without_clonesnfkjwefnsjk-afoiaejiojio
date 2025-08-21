//MISTRAL-7B DATASET v1.0 Category: Password management ; Style: Claude Shannon
#define SIZE 10
#define KEY 0b11011010

typedef struct {
    char user[32];
    char pass[32];
} Password;

Password passwords[SIZE];

void encrypt(char *str, int key) {
    for (int i = 0; str[i]; i++) {
        str[i] = ((str[i] << key) & 0xFF) | ((str[i] >> (8 - key)) & 0xFF);
    }
}

void decrypt(char *str, int key) {
    for (int i = 0; str[i]; i++) {
        str[i] = ((str[i] >> key) & 0xFF) | ((str[i] << (8 - key)) & 0xFF);
    }
}

void addPassword(int index, char *user, char *pass) {
    strcpy(passwords[index].user, user);
    encrypt(passwords[index].pass, KEY);
}

void viewPassword(int index) {
    decrypt(passwords[index].pass, KEY);
    printf("User: %s\nPassword: %s\n", passwords[index].user, passwords[index].pass);
}

void deletePassword(int index) {
    strcpy(passwords[index].user, "");
    strcpy(passwords[index].pass, "");
}

int main() {
    addPassword(0, "JohnDoe", "password123");
    addPassword(1, "JaneDoe", "qwerty456");

    printf("Password Manager\n");
    while (1) {
        printf("\n1. View Password\n2. Add Password\n3. Delete Password\n4. Exit\n");
        int choice;
        scanf("%d", &choice);

        int index;
        switch (choice) {
            case 1:
                printf("Enter index: ");
                scanf("%d", &index);
                viewPassword(index % SIZE);
                break;
            case 2:
                printf("Enter index: ");
                scanf("%d", &index);
                printf("Enter user: ");
                char user[32];
                scanf("%s", user);
                printf("Enter password: ");
                char pass[32];
                scanf("%s", pass);
                addPassword(index % SIZE, user, pass);
                break;
            case 3:
                printf("Enter index: ");
                scanf("%d", &index);
                deletePassword(index % SIZE);
                break;
            case 4:
                return 0;
        }
    }

    return 0;
}