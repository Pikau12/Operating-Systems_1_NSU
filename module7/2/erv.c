#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <signal.h>

#define BACKLOG   5
#define BUF_SIZE 1025

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <IP_ADDRESS> <PORT>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *ip   = argv[1];
    int port = atoi(argv[2]);

    int listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    int opt = 1;
    if (setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        perror("setsockopt");
        close(listen_fd);
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in serv_addr;
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(port);
    if (inet_pton(AF_INET, ip, &serv_addr.sin_addr) <= 0) {
        perror("inet_pton");
        close(listen_fd);
        exit(EXIT_FAILURE);
    }

    if (bind(listen_fd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind");
        close(listen_fd);
        exit(EXIT_FAILURE);
    }

    if (listen(listen_fd, BACKLOG) < 0) {
        perror("listen");
        close(listen_fd);
        exit(EXIT_FAILURE);
    }

    signal(SIGCHLD, SIG_IGN);
    printf("Server listening on %s:%d (backlog=%d)\n", ip, port, BACKLOG);

    while (1) {
        struct sockaddr_in cli_addr;
        socklen_t cli_len = sizeof(cli_addr);

        int conn_fd = accept(listen_fd, (struct sockaddr*)&cli_addr, &cli_len);
        if (conn_fd < 0) {
            perror("accept");
            continue;
        }

        pid_t pid = fork();
        if (pid < 0) {
            perror("fork");
            close(conn_fd);
            continue;
        }

        if (pid == 0) {
            close(listen_fd);

            char buf[BUF_SIZE];
            ssize_t n;

            printf("Client %s:%d connected (pid=%d)\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port), getpid());

            while ((n = recv(conn_fd, buf, BUF_SIZE, 0)) > 0) {
                printf("\n\nReceived %zd bytes from client %s:%d (pid=%d)\n",n, (cli_addr.sin_addr), ntohs(cli_addr.sin_port), getpid());
                buf[n] = '\0';
                printf("Echo: %s", buf);
                
                ssize_t total_sent = 0;
                while (total_sent < n) {
                    ssize_t sent = send(conn_fd, buf + total_sent, n - total_sent, 0);
                    if (sent < 0) {
                        perror("send");
                        break;
                    }
                    total_sent += sent;
                }
            }
            if (n < 0) perror("recv");

            printf("Client %s:%d disconnected (pid=%d)\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port), getpid());

            close(conn_fd);
            exit(EXIT_SUCCESS);
        } else {
            close(conn_fd);
        }
    }

    close(listen_fd);
    return 0;
}