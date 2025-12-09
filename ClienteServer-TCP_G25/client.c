/* client.c */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if defined WIN32
#include <winsock.h>
#else
#define closesocket close
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <netdb.h>
#endif

#define SERVER_PORT 29100     // Porta server
#define BUFFER_LENGTH 512     // Dimensione buffer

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
    WSADATA wsadata;
    if (WSAStartup(MAKEWORD(2, 2), &wsadata) != 0) {
        PrintError("Errore inizializzazione Winsock");
        return -1;
    }
#endif

    int clientSocket;
    struct sockaddr_in serverAddress;
    struct hostent *serverHost;
    char serverName[BUFFER_LENGTH];

    // Creazione socket TCP client
    clientSocket = socket(PF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (clientSocket < 0) {
        PrintError("Creazione socket client fallita");
        CleanupWinSock();
        return -1;
    }

    // Inserisci hostname server
    printf("Inserisci hostname server (es. localhost): ");
    scanf("%s", serverName);

    // Risoluzione nome host in indirizzo IP
    serverHost = gethostbyname(serverName);
    if (serverHost == NULL) {
        PrintError("gethostbyname fallito");
        closesocket(clientSocket);
        CleanupWinSock();
        return -1;
    }

    memset(&serverAddress, 0, sizeof(serverAddress));
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(SERVER_PORT);
    memcpy(&serverAddress.sin_addr, serverHost->h_addr, serverHost->h_length);

    // Connessione al server
    if (connect(clientSocket, (struct sockaddr*)&serverAddress, sizeof(serverAddress)) < 0) {
        PrintError("Connessione fallita");
        closesocket(clientSocket);
        CleanupWinSock();
        return -1;
    }

    // Ricezione messaggio di benvenuto
    char buffer[BUFFER_LENGTH];
    int bytesReceived = recv(clientSocket, buffer, BUFFER_LENGTH - 1, 0);
    if (bytesReceived > 0) {
        buffer[bytesReceived] = '\0';
        printf("Server: %s\n", buffer);
    }

    // Inserimento operazione
    char operationCode;
    printf("Inserisci operazione (A,S,M,D): ");
    scanf(" %c", &operationCode); // Lo spazio pulisce il buffer
    send(clientSocket, &operationCode, 1, 0);

    // Ricezione descrizione operazione
    bytesReceived = recv(clientSocket, buffer, BUFFER_LENGTH - 1, 0);
    if (bytesReceived <= 0) {
        PrintError("Errore ricezione descrizione operazione");
        closesocket(clientSocket);
        CleanupWinSock();
        return -1;
    }
    buffer[bytesReceived] = '\0';
    printf("Operazione scelta: %s\n", buffer);

    // Se client deve terminare
    if (strcmp(buffer, "OPERAZIONE NON VALIDA - CLIENT TERMINATO") == 0) {
        printf("Terminazione richiesta dal protocollo.\n");
        closesocket(clientSocket);
        CleanupWinSock();
        return 0;
    }

    // Inserimento due numeri
    int firstNumber, secondNumber;
    printf("Inserisci due interi separati da spazio: ");
    scanf("%d %d", &firstNumber, &secondNumber);

    // Invio numeri convertiti in network order
    int netFirst = htonl(firstNumber);
    int netSecond = htonl(secondNumber);
    send(clientSocket, (char*)&netFirst, sizeof(int), 0);
    send(clientSocket, (char*)&netSecond, sizeof(int), 0);

    // Ricezione risultato
    int networkResult, result;
    bytesReceived = recv(clientSocket, (char*)&networkResult, sizeof(int), 0);
    if (bytesReceived == sizeof(int)) {
        result = ntohl(networkResult);
        printf("Risultato ricevuto dal server: %d\n", result);
    } else {
        PrintError("Errore ricezione risultato");
    }

    // Chiusura socket
    closesocket(clientSocket);
    CleanupWinSock();
    system("pause");
    return 0;
}

