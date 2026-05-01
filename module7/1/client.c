#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>        
#include <arpa/inet.h>     
#include <sys/socket.h>     

#define BUF_SIZE 1024

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <server_ip> <server_port>\n", argv[0]);
        exit(EXIT_FAILURE);
    }
    const char *srv_ip = argv[1];
    int port = atoi(argv[2]);

    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in serv_addr = {0};
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port   = htons(port);
    if (inet_pton(AF_INET, srv_ip, &serv_addr.sin_addr) != 1) {
        perror("inet_pton");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    printf("UDP client started. Type messages to send to server %s:%d\n", srv_ip, port);
    char buf[BUF_SIZE];
    while (fgets(buf, sizeof(buf), stdin)) {
        size_t len = strlen(buf);

        if (sendto(sockfd, buf, len, 0, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
            perror("sendto");
            break;
        }

        struct sockaddr_in from;
        socklen_t fromlen = sizeof(from);
        ssize_t n = recvfrom(sockfd, buf, sizeof(buf), 0, (struct sockaddr*)&from, &fromlen);
        if (n < 0) {
            perror("recvfrom");
            break;
        }
            
        buf[n] = '\0';
        if (n != len || buf[n-1] != '\n') {
            fprintf(stderr, "Warning: received data length mismatch or missing newline.\n");
            fprintf(stderr, "Expected %zu bytes, got %zd bytes.\n", len, n);
            continue;
        }

        printf("Echo: %s", buf);
    }

    close(sockfd);
    return 0;
}