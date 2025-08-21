//Falcon2-11B DATASET v1.0 Category: Resume Parsing System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>
#include <errno.h>
#include <ctype.h>

struct Resume {
    char *name;
    char *email;
    char *phone;
    char *address;
    char *education;
    char *skills;
};

void *parse_resume(void *arg) {
    struct Resume *resume = (struct Resume *)arg;

    printf("Parsing resume for: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Address: %s\n", resume->address);
    printf("Education: %s\n", resume->education);
    printf("Skills: %s\n", resume->skills);
}

int main() {
    struct Resume res = {
       .name = "John Doe",
       .email = "john@example.com",
       .phone = "1234567890",
       .address = "123 Main St",
       .education = "Bachelor's degree in Computer Science",
       .skills = "Programming Languages: C, Java, Python"
    };

    pthread_t threads[3];
    struct Resume *resume = &res;

    pthread_create(&threads[0], NULL, parse_resume, resume);
    pthread_create(&threads[1], NULL, parse_resume, resume);
    pthread_create(&threads[2], NULL, parse_resume, resume);

    pthread_join(threads[0], NULL);
    pthread_join(threads[1], NULL);
    pthread_join(threads[2], NULL);

    return 0;
}