#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>         
#include <arpa/inet.h>      
#include <sys/socket.h>
#include <netinet/in.h>

#define BUF_SIZE 1024

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <server_ip> <server_port>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *srv_ip = argv[1];
    int port = atoi(argv[2]);

    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return EXIT_FAILURE;
    }

    struct sockaddr_in serv_addr = {0};
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port   = htons(port);
    if (inet_pton(AF_INET, srv_ip, &serv_addr.sin_addr) != 1) {
        perror("inet_pton");
        close(sockfd);
        return EXIT_FAILURE;
    }

    if (connect(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("connect");
        close(sockfd);
        return EXIT_FAILURE;
    }

    printf("Connected to %s:%d\n", srv_ip, port);

    char buf_send[BUF_SIZE];
    char buf_recv[BUF_SIZE];
    while (fgets(buf_send, sizeof(buf_send), stdin)) {
        size_t len = strlen(buf_send);
        ssize_t sent = send(sockfd, buf_send, len, 0);
        if (sent < 0) {
            perror("send");
            break;
        }
        if ((size_t)sent != len) {
            fprintf(stderr, "Warning: sent only %zd of %zu bytes\n", sent, len);
        }

        ssize_t recvd = recv(sockfd, buf_recv, sizeof(buf_recv)-1, 0);
        if (recvd < 0) {
            perror("recv");
            break;
        }
        if (recvd == 0) {
            fprintf(stderr, "Server closed connection\n");
            break;
        }
        buf_recv[recvd] = '\0';
        if ((size_t)recvd != len || buf_recv[recvd-1] != '\n') {
            fprintf(stderr, "\nWarning: received data length mismatch or missing newline.\n");
            fprintf(stderr, "Expected %zu bytes, got %zd bytes.\n", len, recvd);
            continue;
        }

        printf("Echo: %s", buf_recv);
    }

    close(sockfd);
    return 0;
}