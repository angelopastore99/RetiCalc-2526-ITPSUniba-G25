/* server.c */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Gestione portabilità tra Windows e Linux/macOS
#if defined WIN32
#include <winsock.h>
#else
#define closesocket close
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <netinet/in.h>
#endif

#define SERVER_PORT 29100     // Porta di ascolto
#define MAX_BACKLOG 8         // Lunghezza della coda di connessione
#define BUFFER_LENGTH 512     // Dimensione buffer generico

// Funzione per stampare errori
void PrintError(char *errorMessage) {
    printf("%s\n", errorMessage);
}

// Funzione per chiudere Winsock su Windows
void CleanupWinSock() {
#if defined WIN32
    WSACleanup();
#endif
}

int main() {
#if defined WIN32
    WSADATA wsaData;
    int wsaInitResult = WSAStartup(MAKEWORD(2, 2), &wsaData); // Inizializza Winsock
    if (wsaInitResult != 0) {
        PrintError("Errore inizializzazione Winsock");
        return -1;
    }
#endif

    // Creazione socket server TCP
    int serverSocket = socket(PF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (serverSocket < 0) {
        PrintError("Creazione socket server fallita");
        CleanupWinSock();
        return -1;
    }

    // Struttura indirizzo server
    struct sockaddr_in serverAddress;
    memset(&serverAddress, 0, sizeof(serverAddress));       // Azzeramento struttura
    serverAddress.sin_family      = AF_INET;                // IPv4
    serverAddress.sin_addr.s_addr = htonl(INADDR_ANY);      // Accetta connessioni da tutte le interfacce
    serverAddress.sin_port        = htons(SERVER_PORT);     // Imposta porta

    // Bind della socket
    if (bind(serverSocket, (struct sockaddr*) &serverAddress, sizeof(serverAddress)) < 0) {
        PrintError("Bind della socket fallito");
        closesocket(serverSocket);
        CleanupWinSock();
        return -1;
    }

    // Metti socket in ascolto
    if (listen(serverSocket, MAX_BACKLOG) < 0) {
        PrintError("Listen fallito");
        closesocket(serverSocket);
        CleanupWinSock();
        return -1;
    }

    printf("Server in ascolto sulla porta %d...\n", SERVER_PORT);

    // Ciclo infinito per gestire i client
    struct sockaddr_in clientAddress;
    int clientSocket;
    int clientAddressLength;

    while (1) {
        clientAddressLength = sizeof(clientAddress);
        printf("In attesa di nuove connessioni...\n");

        // Accept client
        clientSocket = accept(serverSocket, (struct sockaddr*) &clientAddress, &clientAddressLength);
        if (clientSocket < 0) {
            PrintError("Accept fallito");
            continue; // Non chiudere server, attendi prossimo client
        }

        printf("Client connesso: %s\n", inet_ntoa(clientAddress.sin_addr));

        // Invia messaggio di benvenuto al client
        char *welcomeMessage = "Connessione stabilita con il server";
        send(clientSocket, welcomeMessage, strlen(welcomeMessage), 0);

        // Ricezione codice operazione dal client
        char operationBuffer[BUFFER_LENGTH];
        int bytesReceived = recv(clientSocket, operationBuffer, BUFFER_LENGTH - 1, 0);

        if (bytesReceived > 0) {
            operationBuffer[bytesReceived] = '\0'; // Termina stringa
            char operationCode = operationBuffer[0]; // Prende primo carattere come operazione
            char *operationDescription = NULL;       // Descrizione dell’operazione
            int isMathOperation = 1;                 // Flag operazione matematica

            // Determina tipo operazione
            switch (operationCode) {
                case 'A': case 'a': operationDescription = "ADDIZIONE"; break;
                case 'S': case 's': operationDescription = "SOTTRAZIONE"; break;
                case 'M': case 'm': operationDescription = "MOLTIPLICAZIONE"; break;
                case 'D': case 'd': operationDescription = "DIVISIONE"; break;
                default:
                    operationDescription = "OPERAZIONE NON VALIDA - CLIENT TERMINATO";
                    isMathOperation = 0;
                    break;
            }

            // Invia descrizione operazione al client
            send(clientSocket, operationDescription, strlen(operationDescription), 0);

            // Se è un'operazione matematica, riceve due numeri interi
            if (isMathOperation) {
                int firstNumber, secondNumber, result = 0;

                // Ricezione primo numero
                recv(clientSocket, (char*)&firstNumber, sizeof(int), 0);
                firstNumber = ntohl(firstNumber); // Conversione network → host

                // Ricezione secondo numero
                recv(clientSocket, (char*)&secondNumber, sizeof(int), 0);
                secondNumber = ntohl(secondNumber);

                // Calcolo risultato
                if (operationCode == 'A' || operationCode == 'a') result = firstNumber + secondNumber;
                else if (operationCode == 'S' || operationCode == 's') result = firstNumber - secondNumber;
                else if (operationCode == 'M' || operationCode == 'm') result = firstNumber * secondNumber;
                else if (operationCode == 'D' || operationCode == 'd') {
                    result = (secondNumber != 0) ? (firstNumber / secondNumber) : 0; // Divisione per zero gestita
                }

                // Invio risultato al client
                int networkResult = htonl(result);
                send(clientSocket, (char*)&networkResult, sizeof(int), 0);
                printf("Risultato inviato: %d\n", result);
            }
        }

        // Chiusura socket client
        closesocket(clientSocket);
        printf("Client disconnesso.\n\n");
    }

    return 0;
}

