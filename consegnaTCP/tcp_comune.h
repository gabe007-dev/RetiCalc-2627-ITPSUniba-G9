#ifndef TCP_COMUNE_H
#define TCP_COMUNE_H

#ifdef _WIN32
#include <winsock2.h>
typedef SOCKET Socket;
typedef int LunghezzaIndirizzo;
#define SOCKET_NON_VALIDA INVALID_SOCKET
#else
#include <arpa/inet.h>
#include <signal.h>
#include <sys/socket.h>
#include <unistd.h>
typedef int Socket;
typedef socklen_t LunghezzaIndirizzo;
#define SOCKET_NON_VALIDA (-1)
#define closesocket close
#endif

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PORTA_SERVER 27015
#define DIM_BUFFER 128
#define SALUTO "connessione avvenuta"

static int avvia_socket(void) {
#ifdef _WIN32
    WSADATA dati;
    return WSAStartup(MAKEWORD(2, 2), &dati) == 0;
#else
    /* Una scrittura verso un client disconnesso deve restituire un errore. */
    return signal(SIGPIPE, SIG_IGN) != SIG_ERR;
#endif
}

static void termina_socket(void) {
#ifdef _WIN32
    WSACleanup();
#endif
}

/* Le stringhe inviate terminano con '\n'. */
static int invia_riga(Socket socket_connessa, const char *riga) {
    int lunghezza = (int)strlen(riga);
    int inviati = 0;
    while (inviati < lunghezza) {
        int n = (int)send(socket_connessa, riga + inviati, lunghezza - inviati, 0);
        if (n <= 0) {
            return 0;
        }
        inviati += n;
    }
    return 1;
}

static int ricevi_riga(Socket socket_connessa, char riga[DIM_BUFFER]) {
    for (int i = 0; i < DIM_BUFFER - 1; i++) {
        if (recv(socket_connessa, &riga[i], 1, 0) <= 0 || riga[i] == '\0') {
            return 0;
        }
        if (riga[i] == '\n') {
            riga[i] = '\0';
            return 1;
        }
    }
    return 0;
}

#endif
