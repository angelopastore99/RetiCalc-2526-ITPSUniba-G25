README – Progetto Laboratorio di Reti: Applicazione UDP Client-Server

Studente: Angelo Pastore 
Gruppo: G25
Sistema Operativo di Sviluppo: Windows 11 (Ambiente MinGW/GCC)

Descrizione del Progetto

Questa applicazione è la variante UDP del servizio di calcolo remoto.
A differenza della versione TCP, questa implementazione utilizza un protocollo senza connessione (connectionless).
Il comportamento funzionale rimane invariato: il client invia operazione e numeri, il server calcola e restituisce il risultato.
Cambia però la modalità di scambio dei messaggi sulla rete.

Istruzioni per la Compilazione

Il progetto richiede il linking della libreria Winsock (-lws2_32) su Windows.

Aprire il terminale nella cartella del progetto ed eseguire:

Compilazione del Server UDP:

gcc server_udp.c -o server_udp.exe -lws2_32

Compilazione del Client UDP:

gcc client_udp.c -o client_udp.exe -lws2_32

Istruzioni per l’Esecuzione

Passo 1 – Avvio Server

Aprire il terminale e eseguire:

.\server_udp.exe

Il server rimarrà in ascolto di datagrammi sulla porta 29101.
Se la porta è occupata (errore bind failed), chiudere eventuali istanze precedenti di server TCP o UDP.

Passo 2 – Avvio Client

Aprire un nuovo terminale e eseguire:

.\client_udp.exe

Passo 3 – Utilizzo

Inserire il nome del server: localhost.

Inserire l’operazione desiderata (A, S, M, D).
Nota: non viene mostrato il messaggio "connessione avvenuta" perché UDP è connectionless.

Inserire due numeri interi.

Il client visualizzerà il risultato ricevuto dal server.

Dettagli Implementativi e Differenze rispetto a TCP

Creazione della Socket

socket(PF_INET, SOCK_DGRAM, IPPROTO_UDP) indica lo scambio di pacchetti singoli (datagrammi) invece di un flusso affidabile.

Assenza di Connessione (Connectionless)

Server: rimosse listen() e accept(); dopo bind() è subito pronto a ricevere dati.

Client: rimosso connect(); invia pacchetti direttamente all’IP del server.

Funzioni di I/O (sendto e recvfrom)

Necessarie perché UDP non ha canale dedicato tra client e server.

recvfrom() riempie una struct sockaddr_in con l’indirizzo del mittente, usata poi in sendto() per rispondere correttamente.

Gestione della Risposta

UDP non permette di sapere se un client è “arrivato” finché non invia il primo pacchetto.

Il protocollo applicativo è stato modificato eliminando il messaggio iniziale “connessione avvenuta”.

Flusso dell’applicazione

Il client invia la lettera dell’operazione, poi i due numeri.

Il server calcola e invia il risultato direttamente al client mittente.




