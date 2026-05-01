#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>         
#include <arpa/inet.h>      
#include <sys/socket.h>    

#define PORT    12345
#define BUF_SZ  1024

int main(void) {
    int sockfd;
    struct sockaddr_in addr, cli;
    char buf[BUF_SZ];
    socklen_t cli_len = sizeof(cli);

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) { perror("socket"); return 1; }

    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(PORT);
    if (bind(sockfd, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
        perror("bind"); close(sockfd); return 1;
    }
    printf("UDP-server listening on port %d\n", PORT);

    while (1) {
        ssize_t n = recvfrom(sockfd, buf, BUF_SZ, 0, (struct sockaddr*)&cli, &cli_len);
        if (n < 0) { perror("recvfrom"); break; }

        char ip[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &cli.sin_addr, ip, sizeof(ip));
        printf("Received %zd bytes from %s:%d\n", n, ip, ntohs(cli.sin_port));

        if (sendto(sockfd, buf, n, 0, (struct sockaddr*)&cli, cli_len) < 0) {
            perror("sendto"); 
            break;
        }
    }

    close(sockfd);
    return 0;
}