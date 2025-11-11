#include <winsock2.h>
#include <ws2tcpip.h>
#include <iostream>
#include <string>
#include <thread>

#pragma comment(lib, "ws2_32.lib")

#define PORT 5555
#define BUFFER_SIZE 1024

void receive_messages(SOCKET sock) {
    char buffer[BUFFER_SIZE];
    while (true) {
        int bytesReceived = recv(sock, buffer, BUFFER_SIZE - 1, 0);
        if (bytesReceived > 0) {
            buffer[bytesReceived] = '\0';
            std::cout << "\n📩 " << buffer << "\n> ";
            std::cout.flush();
        } else if (bytesReceived == 0) {
            std::cout << "🔴 Server disconnected.\n";
            break;
        } else {
            break;
        }
    }
}

int main(int argc, char* argv[]) {
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        std::cerr << "WSAStartup failed\n";
        return 1;
    }

    std::string server_ip = "127.0.0.1";
    if (argc > 1) server_ip = argv[1];

    SOCKET sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == INVALID_SOCKET) {
        std::cerr << "Socket creation failed\n";
        WSACleanup();
        return 1;
    }

    sockaddr_in serv_addr{};
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, server_ip.c_str(), &serv_addr.sin_addr);

    if (connect(sock, (sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        std::cerr << "Connection failed\n";
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    std::cout << "Connected to server at " << server_ip << ":" << PORT << "\n";
    std::thread receiver(receive_messages, sock);
    receiver.detach();

    std::string input;
    std::cout << "> ";
    while (true) {
        std::getline(std::cin, input);
        if (input == "exit" || input == "quit") break;
        send(sock, input.c_str(), (int)input.size(), 0);
    }

    closesocket(sock);
    WSACleanup();
    return 0;
}
