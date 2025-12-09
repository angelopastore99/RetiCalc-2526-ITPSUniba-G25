/* server_udp.c */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if defined WIN32 || defined _WIN32
#include <winsock.h>
#else
#define closesocket close
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <netinet/in.h>
#endif

#define SERVER_UDP_PORT 29101      // Porta server UDP
#define BUFFER_LENGTH 512          // Dimensione buffer generico

// Funzione gestione errori
void PrintError(char *errorMessage) {
    printf("%s\n", errorMessage);
}

// Pulizia Winsock
void CleanupWinSock() {
#if defined WIN32
    WSACleanup();
#endif
}

int main() {
#if defined WIN32
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2,2), &wsaData) != 0) {
        PrintError("Errore inizializzazione Winsock");
        return -1;
    }
#endif

    // Creazione socket UDP
    int udpServerSocket = socket(PF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (udpServerSocket < 0) {
        PrintError("Creazione socket UDP fallita");
        CleanupWinSock();
        return -1;
    }

    // Struttura indirizzo server
    struct sockaddr_in serverAddress;
    memset(&serverAddress, 0, sizeof(serverAddress));
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_addr.s_addr = htonl(INADDR_ANY);
    serverAddress.sin_port = htons(SERVER_UDP_PORT);

    // Bind socket a indirizzo e porta
    if (bind(udpServerSocket, (struct sockaddr*)&serverAddress, sizeof(serverAddress)) < 0) {
        PrintError("Bind fallito");
        closesocket(udpServerSocket);
        CleanupWinSock();
        return -1;
    }

    printf("Server UDP in ascolto sulla porta %d...\n", SERVER_UDP_PORT);

    struct sockaddr_in clientAddress;
    int clientAddrLen;
    char buffer[BUFFER_LENGTH];

    while (1) {
        clientAddrLen = sizeof(clientAddress);
        printf("\nIn attesa di datagramma (operazione)...\n");

        int bytesReceived = recvfrom(udpServerSocket, buffer, BUFFER_LENGTH-1, 0,
                                     (struct sockaddr*)&clientAddress, &clientAddrLen);

        if (bytesReceived > 0) {
            buffer[bytesReceived] = '\0';
            printf("Richiesta da %s. Operazione: %s\n",
                   inet_ntoa(clientAddress.sin_addr), buffer);

            char operationCode = buffer[0];
            char *replyMessage = NULL;
            int isMathOperation = 1;

            switch (operationCode) {
                case 'A': case 'a': replyMessage = "ADDIZIONE"; break;
                case 'S': case 's': replyMessage = "SOTTRAZIONE"; break;
                case 'M': case 'm': replyMessage = "MOLTIPLICAZIONE"; break;
                case 'D': case 'd': replyMessage = "DIVISIONE"; break;
                default:
                    replyMessage = "TERMINE PROCESSO CLIENT";
                    isMathOperation = 0;
                    break;
            }

            // Invia descrizione operazione
            sendto(udpServerSocket, replyMessage, strlen(replyMessage), 0,
                   (struct sockaddr*)&clientAddress, clientAddrLen);

            if (isMathOperation) {
                int firstNumber, secondNumber, result = 0;

                // Ricezione primo numero
                recvfrom(udpServerSocket, (char*)&firstNumber, sizeof(int), 0,
                         (struct sockaddr*)&clientAddress, &clientAddrLen);
                firstNumber = ntohl(firstNumber);

                // Ricezione secondo numero
                recvfrom(udpServerSocket, (char*)&secondNumber, sizeof(int), 0,
                         (struct sockaddr*)&clientAddress, &clientAddrLen);
                secondNumber = ntohl(secondNumber);

                // Calcolo risultato
                if (operationCode == 'A' || operationCode == 'a') result = firstNumber + secondNumber;
                else if (operationCode == 'S' || operationCode == 's') result = firstNumber - secondNumber;
                else if (operationCode == 'M' || operationCode == 'm') result = firstNumber * secondNumber;
                else if (operationCode == 'D' || operationCode == 'd') result = (secondNumber != 0) ? (firstNumber / secondNumber) : 0;

                int netResult = htonl(result);
                sendto(udpServerSocket, (char*)&netResult, sizeof(int), 0,
                       (struct sockaddr*)&clientAddress, clientAddrLen);

                printf("Risultato %d inviato al client.\n", result);
            }
        }
    }
}

