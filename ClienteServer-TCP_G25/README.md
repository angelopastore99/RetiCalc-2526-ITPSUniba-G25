README – Progetto Laboratorio di Reti: Applicazione TCP Client-Server

Studente: Angelo Pastore
Gruppo: G25
Sistema Operativo di Sviluppo: Windows 10/11 (Ambiente MinGW/GCC)

Descrizione del Progetto

Questa applicazione implementa un sistema Client-Server basato sul protocollo TCP utilizzando le socket API in C.

Funzionalità principali:

Server: rimane in ascolto su una porta specifica e gestisce le richieste in modo iterativo.

Client: si connette, sceglie un’operazione matematica (Addizione, Sottrazione, Moltiplicazione, Divisione) e invia i dati necessari.

Server: esegue il calcolo e restituisce il risultato.

Il codice è progettato per essere portabile, compilabile sia su Windows che su sistemi Unix-like senza modifiche sostanziali.

Istruzioni per la Compilazione

Il progetto richiede il linking della libreria Winsock (-lws2_32) su Windows.

Aprire il terminale nella cartella del progetto ed eseguire:

Compilazione del Server:

gcc server.c -o server.exe -lws2_32

Nota: il flag -lws2_32 è necessario per le funzioni WSAStartup, socket, ecc.

Compilazione del Client:

gcc client.c -o client.exe -lws2_32

Istruzioni per l’Esecuzione

Passo 1 – Avvio Server

Aprire il terminale e eseguire:

.\server.exe

Se richiesto dal Firewall di Windows, consentire l’accesso alla rete privata.
Il server confermerà di essere in ascolto sulla porta TCP 29100.

Passo 2 – Avvio Client

Aprire un nuovo terminale e eseguire:

.\client.exe

Passo 3 – Utilizzo

Inserire il nome del server (localhost o 127.0.0.1).

Attendere il messaggio "connessione avvenuta".

Inserire l’iniziale dell’operazione desiderata:

A = Addizione

S = Sottrazione

M = Moltiplicazione

D = Divisione

Inserire due numeri interi separati da uno spazio (es. 10 5).

Il client mostrerà il risultato ricevuto dal server.

Scelte Progettuali e Dettagli Implementativi

Portabilità (Direttive al Preprocessore)

Utilizzo di #if defined WIN32 per distinguere Windows e Unix.

Windows: <winsock.h>, inizializzazione con WSAStartup() e pulizia con WSACleanup().

Unix/Linux: header POSIX (<sys/socket.h>, <arpa/inet.h>, <unistd.h>) e macro per mappare closesocket in close.

Gestione degli Indirizzi e Risoluzione DNS

Server: INADDR_ANY permette di accettare connessioni da qualsiasi interfaccia di rete.

Client: gethostbyname() consente di usare indirizzo IP o nome host.

Gestione dei Dati e Endianness

Conversione interi con htonl() (Host → Network) prima di inviare.

Conversione ricevuti con ntohl() (Network → Host) per garantire corretto funzionamento indipendentemente dall’architettura.

Architettura Iterativa

Server gestisce un client alla volta in un ciclo while(1).

accept() blocca finché non arriva un client, esegue il protocollo, chiude la socket e torna in ascolto.

Pulizia del Buffer di Input

Nel client, scanf(" %c", ...) consuma eventuali caratteri \n rimasti nel buffer, evitando input errati.