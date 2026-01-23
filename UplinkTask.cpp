#include "UplinkTask.hpp"
#include "Mutex.hpp"
#include <iostream>
#include <string>

// This tells the linker to include the networking library
#pragma comment(lib, "Ws2_32.lib")

extern Sentinel::Mutex g_logLogger;

namespace Sentinel {

    void UplinkTask::run() {
        // 1. Setup Windows Sockets
        WSADATA wsaData;
        WSAStartup(MAKEWORD(2, 2), &wsaData);

        SOCKET serverSocket = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);

        sockaddr_in serverAddr;
        serverAddr.sin_family = AF_INET;
        serverAddr.sin_port = htons(8080); // Listening on Port 8080
        serverAddr.sin_addr.s_addr = INADDR_ANY;

        bind(serverSocket, (sockaddr*)&serverAddr, sizeof(serverAddr));

        {
            Sentinel::LockGuard lock(g_logLogger);
            printf("[Uplink] Ground Station Listener started on UDP Port 8080...\n");
        }

        char buffer[1024];
        sockaddr_in clientAddr;
        int clientSize = sizeof(clientAddr);

        while (true) {
            // 2. Block until a UDP packet arrives
            int bytesReceived = recvfrom(serverSocket, buffer, 1024, 0, (sockaddr*)&clientAddr, &clientSize);

            if (bytesReceived > 0) {
                buffer[bytesReceived] = '\0';
                int receivedId = atoi(buffer); // Convert string to int

                {
                    Sentinel::LockGuard lock(g_logLogger);
                    printf("[Uplink] RADIO SIGNAL RECEIVED: Data = %s\n", buffer);
                }

                // 3. Forward the command to the Command Handler
                _cmdHandler.sendCommand(static_cast<CommandID>(receivedId));
            }
        }

        closesocket(serverSocket);
        WSACleanup();
    }
}