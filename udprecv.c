#include <stdio.h>
#include <stdlib.h>
#include <winsock2.h>
#include <ws2tcpip.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    // Check clis are correct
    if (argc != 2) {
        printf("Usage: %s <port>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Default windows import
    struct WSAData wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        fprintf(stderr, "WSAStartup failed.\n");
        return EXIT_FAILURE;
    }

    int my_port = atoi(argv[1]);
    if (my_port <= 0 || my_port > 65535) {
        fprintf(stderr, "Invalid port number: %s\n", argv[1]);
        WSACleanup();
        return EXIT_FAILURE;
    }

    // Create struct sockaddr_in, which holds socket address info
    struct sockaddr_in my_addr = {
        .sin_family = AF_INET,              // Address family (IPv4)
        .sin_addr.s_addr = INADDR_ANY,      // Listen on all local network interfaces
        .sin_port = htons((u_short)my_port) // Port number, converted to Network Byte Order
    };

    SOCKET udp_rx_socket = socket(AF_INET, SOCK_DGRAM, 0);
    if (udp_rx_socket == INVALID_SOCKET) {
        fprintf(stderr, "Failed to create UDP socket (WSAGetLastError: %d)\n", WSAGetLastError());
        WSACleanup();
        return EXIT_FAILURE;
    }

    // bind() associates the socket with the local IP and port
    int result = bind(udp_rx_socket, (struct sockaddr *)&my_addr, sizeof(my_addr));
    if (result == SOCKET_ERROR) {
        fprintf(stderr, "bind() failed on port %u (WSA error: %d)\n", my_port, WSAGetLastError());
        closesocket(udp_rx_socket);
        WSACleanup();
        return EXIT_FAILURE;
    }

    printf("Listening for UDP datagrams on port %d...\n", my_port);

    char buffer[BUFFER_SIZE];
    struct sockaddr_in peer_addr;
    socklen_t address_len = sizeof(peer_addr);

    // recvfrom() receives a datagram and records the sender's address
    // Leave 1 byte for '\0' in case the sender did not include a null terminator
    int bytes_received = recvfrom(
        udp_rx_socket, 
        buffer, 
        BUFFER_SIZE - 1, 
        0, 
        (struct sockaddr *)&peer_addr, 
        &address_len
    );

    if (bytes_received == SOCKET_ERROR) {
        fprintf(stderr, "recvfrom() failed (WSA error: %d)\n", WSAGetLastError());
        closesocket(udp_rx_socket);
        WSACleanup();
        return EXIT_FAILURE;
    }

    buffer[bytes_received] = '\0';

    // Convert sender IPv4 address back to dotted-quad string
    char sender_ip[INET_ADDRSTRLEN] = "unknown";
    if (inet_ntop(AF_INET, &(peer_addr.sin_addr), sender_ip, sizeof(sender_ip)) == NULL) {
        fprintf(stderr, "inet_ntop() failed (WSA error: %d)\n", WSAGetLastError());
    }

    int sender_port = ntohs(peer_addr.sin_port);
    printf("Received %d bytes from %s:%d: \"%s\"\n", bytes_received, sender_ip, sender_port, buffer);

    closesocket(udp_rx_socket);
    WSACleanup();
    return EXIT_SUCCESS;
}
