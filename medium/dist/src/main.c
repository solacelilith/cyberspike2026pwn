#include <arpa/inet.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

typedef enum service {
    ELECTRICITY,
    COMMUNICATIONS,
    CCTV,
    SEWAGE,
    MANUAL_TEST
} Service;

int check_status(char *ip, int port) {
    struct sockaddr_in server;
    struct timeval tv;

    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("ERROR: unable to create socket\n");
        return -1;
    }

    server.sin_family = AF_INET;
    server.sin_addr.s_addr = inet_addr(ip);
    server.sin_port = htons(port);

    tv.tv_sec  = 2;
    tv.tv_usec = 0;
    setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));
    setsockopt(sockfd, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof(tv));

    if (connect(sockfd, (struct sockaddr *)&server, sizeof(server)) != 0) {
        printf("ERROR: unable to connect to %s:%d\n", ip, port);
        close(sockfd);
        return -1;
    }

    printf("SERVER STATUS: OK\n");

    close(sockfd);
}

int main() {
    bool should_exit = false;
    Service selected_service;

    setbuf(stdin, NULL);
    setbuf(stdout, NULL);

    printf("----------------------------------------------------\n");
    printf("THIS SYSTEM IS OWNED AND OPERATED BY THE GOVERNMENT.\n");
    printf("USING IT WITHOUT PERMISSION WILL RESULT IN ARREST.\n");
    printf("----------------------------------------------------\n");

    while (!should_exit) {
        printf("> ");
        scanf("%d", &selected_service);

        int c;
        while ((c = getchar()) != '\n' && c != EOF);

        switch (selected_service) {
            case ELECTRICITY:
                printf("TESTING ELECTRICITY (10.67.69.1)\n");
                check_status("10.67.69.1", 1337);
                break;
            case COMMUNICATIONS:
                printf("TESTING COMMUNICATIONS (10.67.69.2)\n");
                check_status("10.67.69.2", 1337);
                break;
            case CCTV:
                printf("TESTING CCTV (10.67.69.3)\n");
                check_status("10.67.69.3", 1337);
                break;
            case SEWAGE:
                printf("TESTING SEWAGE (10.67.69.4)\n");
                check_status("10.67.69.4", 1337);
                break;
            case MANUAL_TEST:
                char ip[16];
                int port;

                printf("IP: ");
                read(0, ip, sizeof(ip)*sizeof(ip));
                printf("PORT: ");
                scanf("%d", &port);

                printf("TESTING\n");
                check_status(ip, port);

                break;
            default:
                should_exit = true;
                printf("GOODBYE\n");
                break;
        }
    }

    return EXIT_SUCCESS;
}
