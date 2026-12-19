#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h>
#include <ws2tcpip.h>

int main(int argc, char *argv[]) {
    // Check clis are correct
    if (argc != 4) {
        printf("Usage: %s <peer_ip> <peer_port> <message>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Default windows import
    struct WSAData wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        fprintf(stderr, "WSAStartup failed.\n");
        return EXIT_FAILURE;
    }

    const char *peer_ip = argv[1];
    int peer_port = atoi(argv[2]);
    if (peer_port <= 0 || peer_port > 65535) {
        fprintf(stderr, "Invalid port number: %s\n", argv[1]);
        WSACleanup();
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
        WSACleanup();
        return EXIT_FAILURE;
    } else if (pton_result < 0) {
        fprintf(stderr, "inet_pton error (WSAGetLastError: %d)\n", WSAGetLastError());
        WSACleanup();
        return EXIT_FAILURE;
    }

    // socket() returns a socket descriptor, an intused to refer to the socket
    SOCKET udp_socket = socket(AF_INET, SOCK_DGRAM, 0);
    if (udp_socket == INVALID_SOCKET) {
        fprintf(stderr, "Failed to create UDP socket (WSAGetLastError: %d)\n", WSAGetLastError());
        WSACleanup();
        return EXIT_FAILURE;
    }

    // sendto() sends message to specified address
    // It returns number of bytes sent, which isn't always all of them
    int message_len = (int)strlen(message) + 1;
    int sent = sendto(
        udp_socket, 
        message, 
        message_len, 
        0, 
        (struct sockaddr *)&peer_addr, 
        sizeof(peer_addr)
    );

    if (sent == SOCKET_ERROR) {
        fprintf(stderr, "sendto() failed (WSA error: %d)\n", WSAGetLastError());
        closesocket(udp_socket);
        WSACleanup();
        return EXIT_FAILURE;
    }

    if (sent != message_len) {
        fprintf(stderr, "Partial send: sent %d of %d bytes to %s:%d\n", sent, message_len, peer_ip, peer_port);
        closesocket(udp_socket);
        WSACleanup();
        return EXIT_FAILURE;
    }

    printf("Sent \"%s\" to %s:%d", message, peer_ip, peer_port);
    closesocket(udp_socket);
    WSACleanup();
    return EXIT_SUCCESS;
}
