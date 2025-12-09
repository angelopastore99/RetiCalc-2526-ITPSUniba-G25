/* client_udp.c */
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
#include <netdb.h>
#endif

#define SERVER_UDP_PORT 29101      // Porta server UDP
#define BUFFER_LENGTH 512          // Dimensione buffer per messaggi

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
    int udpClientSocket = socket(PF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (udpClientSocket < 0) {
        PrintError("Creazione socket UDP fallita");
        CleanupWinSock();
        return -1;
    }

    // Inserimento hostname server
    char serverName[BUFFER_LENGTH];
    printf("Inserisci il nome del server (es. localhost): ");
    scanf("%s", serverName);

    struct hostent *serverHost = gethostbyname(serverName);
    if (serverHost == NULL) {
        PrintError("gethostbyname fallito");
        closesocket(udpClientSocket);
        CleanupWinSock();
        return -1;
    }

    // Struttura indirizzo server
    struct sockaddr_in serverAddress;
    memset(&serverAddress, 0, sizeof(serverAddress));
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(SERVER_UDP_PORT);
    memcpy(&serverAddress.sin_addr, serverHost->h_addr, serverHost->h_length);

    // Lettura operazione da inviare
    char operationCode;
    printf("Inserisci operazione (A,S,M,D): ");
    scanf(" %c", &operationCode);

    int serverAddrLen = sizeof(serverAddress);

    // Invio operazione al server
    sendto(udpClientSocket, &operationCode, 1, 0,
           (struct sockaddr*)&serverAddress, serverAddrLen);

    // Ricezione descrizione operazione
    char buffer[BUFFER_LENGTH];
    struct sockaddr_in fromAddress;
    int fromAddrLen = sizeof(fromAddress);

    int bytesReceived = recvfrom(udpClientSocket, buffer, BUFFER_LENGTH-1, 0,
                                 (struct sockaddr*)&fromAddress, &fromAddrLen);

    if (bytesReceived > 0) {
        buffer[bytesReceived] = '\0';
        printf("Server dice: %s\n", buffer);

        // Controllo se terminare
        if (strcmp(buffer, "TERMINE PROCESSO CLIENT") == 0) {
            closesocket(udpClientSocket);
            CleanupWinSock();
            return 0;
        }

        // Lettura due numeri interi
        int firstNumber, secondNumber;
        printf("Inserisci due interi: ");
        scanf("%d %d", &firstNumber, &secondNumber);

        // Conversione in network byte order e invio
        int netFirst = htonl(firstNumber);
        sendto(udpClientSocket, (char*)&netFirst, sizeof(int), 0,
               (struct sockaddr*)&serverAddress, serverAddrLen);

        int netSecond = htonl(secondNumber);
        sendto(udpClientSocket, (char*)&netSecond, sizeof(int), 0,
               (struct sockaddr*)&serverAddress, serverAddrLen);

        // Ricezione risultato
        int netResult, result;
        recvfrom(udpClientSocket, (char*)&netResult, sizeof(int), 0,
                 (struct sockaddr*)&fromAddress, &fromAddrLen);

        result = ntohl(netResult);
        printf("Risultato ricevuto dal server: %d\n", result);
    }

    closesocket(udpClientSocket);
    CleanupWinSock();
    system("pause");
    return 0;
}

