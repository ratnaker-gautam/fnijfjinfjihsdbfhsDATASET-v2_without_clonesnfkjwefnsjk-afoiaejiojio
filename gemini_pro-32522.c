//GEMINI-pro DATASET v1.0 Category: Mailing list manager ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#define MAIL_MAX_SIZE      1024
#define MAIL_MAX_ADDRESSES 10

typedef struct {
    uint32_t id;
    char *from;
    char *to[MAIL_MAX_ADDRESSES];
    size_t num_to;
    char *subject;
    char *body;
    size_t size;
} Mail;

typedef struct {
    Mail *mails[MAIL_MAX_SIZE];
    size_t num_mails;
} MailList;

MailList *mail_list_create()
{
    MailList *list = malloc(sizeof(*list));
    if (!list)
        return NULL;

    list->num_mails = 0;
    return list;
}

void mail_list_destroy(MailList *list)
{
    for (size_t i = 0; i < list->num_mails; i++) {
        Mail *mail = list->mails[i];
        free(mail->from);
        for (size_t j = 0; j < mail->num_to; j++)
            free(mail->to[j]);
        free(mail->subject);
        free(mail->body);
        free(mail);
    }
    free(list);
}

Mail *mail_create(const char *from, const char *to, const char *subject, const char *body)
{
    Mail *mail = malloc(sizeof(*mail));
    if (!mail)
        return NULL;

    mail->id = rand() % UINT32_MAX;
    mail->num_to = 1;
    mail->from = strdup(from);
    mail->to[0] = strdup(to);
    mail->subject = strdup(subject);
    mail->body = strdup(body);
    mail->size = strlen(mail->body);
    return mail;
}

void mail_destroy(Mail *mail)
{
    free(mail->from);
    for (size_t i = 0; i < mail->num_to; i++)
        free(mail->to[i]);
    free(mail->subject);
    free(mail->body);
    free(mail);
}

bool mail_list_add(MailList *list, Mail *mail)
{
    if (list->num_mails == MAIL_MAX_SIZE)
        return false;

    list->mails[list->num_mails++] = mail;
    return true;
}

Mail *mail_list_get(MailList *list, uint32_t id)
{
    for (size_t i = 0; i < list->num_mails; i++) {
        Mail *mail = list->mails[i];
        if (mail->id == id)
            return mail;
    }
    return NULL;
}

void mail_list_print(MailList *list)
{
    for (size_t i = 0; i < list->num_mails; i++) {
        Mail *mail = list->mails[i];
        printf("Mail #%u\n", mail->id);
        printf("From: %s\n", mail->from);
        printf("To: %s\n", mail->to[0]);
        printf("Subject: %s\n", mail->subject);
        printf("Body: %s\n", mail->body);
        printf("Size: %zu\n", mail->size);
    }
}

int main()
{
    MailList *list = mail_list_create();
    if (!list)
        return EXIT_FAILURE;

    Mail *mail = mail_create("john@example.com", "jane@example.com", "Hello", "How are you?");
    if (!mail) {
        mail_list_destroy(list);
        return EXIT_FAILURE;
    }

    if (!mail_list_add(list, mail)) {
        mail_list_destroy(list);
        mail_destroy(mail);
        return EXIT_FAILURE;
    }

    mail = mail_list_get(list, mail->id);
    if (!mail) {
        mail_list_destroy(list);
        return EXIT_FAILURE;
    }

    mail_list_print(list);

    mail_list_destroy(list);
    mail_destroy(mail);

    return EXIT_SUCCESS;
}