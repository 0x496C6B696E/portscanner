#include <stdio.h>
#include <sys/time.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

int main() {
    printf("Scanning all ports (1-65535)...\n");
    
    int sockfd;
    int open_ports = 0;
    
    struct sockaddr_in serv_addr;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    
    for (int port = 1; port <= 65535; port++) {
        if (port % 5000 == 0) {
            printf("Progress: %d/65535 ports checked...\n", port);
        }
        
        sockfd = socket(AF_INET, SOCK_STREAM, 0);
        if (sockfd < 0) {
            continue;
        }
        
        struct timeval timeout;
        timeout.tv_sec = 0;
        timeout.tv_usec = 100000;  // 100ms
        
        setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));
        setsockopt(sockfd, SOL_SOCKET, SO_SNDTIMEO, &timeout, sizeof(timeout));
        
        serv_addr.sin_port = htons(port);
        
        if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) == 0) {
            printf("✓ Port %d is OPEN\n", port);
            open_ports++;
        }
        
        close(sockfd);
    }
    
    printf("\n=============================\n");
    printf("Scanning completed!\n");
    printf("Total ports scanned: 65535\n");
    printf("Open ports found: %d\n", open_ports);
    printf("=============================\n");
    
    return 0;
}