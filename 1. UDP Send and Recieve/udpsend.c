#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    // Check clis are correct
    if (argc != 4) {
        printf("Usage: %s <peer_ip> <peer_port> <message>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *peer_ip = argv[1];
    int peer_port = atoi(argv[2]);
    if (peer_port <= 0 || peer_port > 65535) {
        fprintf(stderr, "Invalid port number: %s\n", argv[2]);
        return EXIT_FAILURE;
    }
    const char *message = argv[3];

    // Create struct sockaddr_in, which holds socket address info
    struct sockaddr_in peer_addr = {
        .sin_family = AF_INET, // Address family
        .sin_port = htons((u_short)peer_port), // Port number, converted to Network Byte Order
    };

    // inet_pton() converts IP from dotted-quad string into unsigned long
    int pton_result = inet_pton(AF_INET, peer_ip, &(peer_addr.sin_addr));
    if (pton_result == 0) {
        fprintf(stderr, "Invalid IPv4 address: %s\n", peer_ip);
        return EXIT_FAILURE;
    } else if (pton_result < 0) {
        fprintf(stderr, "inet_pton() failed: %s\n", strerror(errno));
        return EXIT_FAILURE;
    }

    // socket() returns a socket descriptor, an intused to refer to the socket
    int udp_socket = socket(AF_INET, SOCK_DGRAM, 0);
    if (udp_socket < 0) {
        fprintf(stderr, "Failed to create UDP socket: %s\n", strerror(errno));
        return EXIT_FAILURE;
    }

    // sendto() sends message to specified address
    // It returns number of bytes sent, which isn't always all of them
    size_t message_len = strlen(message) + 1;
    ssize_t sent = sendto(
        udp_socket, 
        message, 
        message_len, 
        0, 
        (struct sockaddr *)&peer_addr, 
        sizeof(peer_addr)
    );

    if (sent < 0) {
        fprintf(stderr, "sendto() failed: %s\n", strerror(errno));
        close(udp_socket);
        return EXIT_FAILURE;
    }

    if ((size_t)sent != message_len) {
        fprintf(stderr, "Partial send: sent %zd of %zu bytes to %s:%d\n", sent, message_len, peer_ip, peer_port);
        close(udp_socket);
        return EXIT_FAILURE;
    }

    printf("Sent \"%s\" to %s:%d\n", message, peer_ip, peer_port);
    close(udp_socket);
    return EXIT_SUCCESS;
}
