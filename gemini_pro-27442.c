//GEMINI-pro DATASET v1.0 Category: Intrusion detection system ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/ioctl.h>
#include <linux/if.h>
#include <linux/if_ether.h>
#include <linux/netlink.h>
#include <linux/rtnetlink.h>

#define BUF_SIZE 8192

int main(int argc, char *argv[])
{
    int fd, nl_fd;
    struct sockaddr_nl sa;
    struct nlmsghdr *nlh;
    struct ifinfomsg *ifi;
    struct rtattr *rta;
    char buf[BUF_SIZE];
    int len;
    int if_index;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    /* Open the netlink socket */
    nl_fd = socket(AF_NETLINK, SOCK_RAW, NETLINK_ROUTE);
    if (nl_fd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    /* Bind the socket to the netlink address */
    memset(&sa, 0, sizeof(sa));
    sa.nl_family = AF_NETLINK;
    sa.nl_pid = getpid();
    sa.nl_groups = RTMGRP_LINK;
    if (bind(nl_fd, (struct sockaddr *)&sa, sizeof(sa)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    /* Get the interface index */
    fd = open("/proc/net/dev", O_RDONLY);
    if (fd == -1) {
        perror("open");
        exit(EXIT_FAILURE);
    }

    while ((len = read(fd, buf, BUF_SIZE)) > 0) {
        char *line = buf;

        while (line != NULL) {
            char *end = strchr(line, '\n');
            if (end != NULL)
                *end = '\0';

            if (strstr(line, argv[1]) != NULL) {
                char *start = strstr(line, ": ");
                if (start != NULL) {
                    start += 2;
                    if_index = atoi(start);
                    break;
                }
            }

            line = end + 1;
        }
    }

    close(fd);

    /* Build the netlink message */
    nlh = (struct nlmsghdr *)malloc(NLMSG_SPACE(sizeof(struct ifinfomsg)));
    if (nlh == NULL) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }

    memset(nlh, 0, NLMSG_SPACE(sizeof(struct ifinfomsg)));
    nlh->nlmsg_len = NLMSG_SPACE(sizeof(struct ifinfomsg));
    nlh->nlmsg_type = RTM_GETLINK;
    nlh->nlmsg_flags = NLM_F_REQUEST;

    ifi = (struct ifinfomsg *)NLMSG_DATA(nlh);
    ifi->ifi_index = if_index;

    rta = (struct rtattr *)((char *)ifi + NLMSG_ALIGN(sizeof(struct ifinfomsg)));
    rta->rta_type = IFLA_IFNAME;
    rta->rta_len = NLMSG_ALIGN(strlen(argv[1]) + 1);

    memcpy(RTA_DATA(rta), argv[1], strlen(argv[1]) + 1);

    /* Send the message */
    if (send(nl_fd, nlh, nlh->nlmsg_len, 0) == -1) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    /* Receive the response */
    memset(buf, 0, BUF_SIZE);
    len = recv(nl_fd, buf, BUF_SIZE, 0);
    if (len == -1) {
        perror("recv");
        exit(EXIT_FAILURE);
    }

    /* Parse the response */
    for (nlh = (struct nlmsghdr *)buf; NLMSG_OK(nlh, len); nlh = NLMSG_NEXT(nlh, len)) {
        struct ifinfomsg *ifi = (struct ifinfomsg *)NLMSG_DATA(nlh);
        struct rtattr *rta;
        int attrlen;

        for (rta = IFLA_RTA(ifi), attrlen = IFLA_PAYLOAD(nlh); attrlen > 0; rta = RTA_NEXT(rta, attrlen), attrlen -= RTA_ALIGN(rta->rta_len)) {
            if (rta->rta_type == IFLA_IFNAME) {
                printf("Interface name: %s\n", (char *)RTA_DATA(rta));
            } else if (rta->rta_type == IFLA_ADDRESS) {
                printf("MAC address: ");
                for (int i = 0; i < RTA_PAYLOAD(rta); i++) {
                    printf("%02x", ((unsigned char *)RTA_DATA(rta))[i]);
                    if (i != RTA_PAYLOAD(rta) - 1)
                        printf(":");
                }
                printf("\n");
            }
        }
    }

    /* Close the socket */
    close(nl_fd);

    return EXIT_SUCCESS;
}