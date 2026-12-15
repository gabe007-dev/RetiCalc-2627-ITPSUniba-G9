#include "../udp_comune.h"
#include <ctype.h>

/* Legge fino a Invio e restituisce 0 se la riga è troppo lunga. */
static int leggi_riga(char testo[DIM_BUFFER]) {
    int lunghezza = 0;
    int carattere = getchar();
    while (carattere != '\n' && carattere != EOF) {
        if (lunghezza < DIM_BUFFER) {
            testo[lunghezza] = (char)carattere;
            lunghezza++;
        }
        carattere = getchar();
    }
    if (lunghezza == DIM_BUFFER) return 0;
    testo[lunghezza] = '\0';
    return 1;
}

/* Un datagramma per la richiesta e uno per la risposta. */
static int chiedi_al_server(Socket socket_client, const struct sockaddr_in *indirizzo_server,
                            const char *richiesta, char risposta[DIM_BUFFER]) {
    int lunghezza = (int)strlen(richiesta);
    if (sendto(socket_client, richiesta, lunghezza, 0,
               (const struct sockaddr *)indirizzo_server, sizeof *indirizzo_server) != lunghezza) {
        return 0;
    }

    struct sockaddr_in mittente;
    while (1) {
        LunghezzaIndirizzo dimensione_mittente = sizeof mittente;
        int byte_ricevuti = (int)recvfrom(socket_client, risposta, DIM_BUFFER - 1, 0,
                              (struct sockaddr *)&mittente, &dimensione_mittente);
        if (byte_ricevuti < 0) return 0;
        if (mittente.sin_addr.s_addr == indirizzo_server->sin_addr.s_addr &&
            mittente.sin_port == indirizzo_server->sin_port) {
            risposta[byte_ricevuti] = '\0';
            return 1;
        }
    }
}

static int scambia_messaggi(Socket socket_client, const struct sockaddr_in *indirizzo_server) {
    char testo[DIM_BUFFER];
    char risposta[DIM_BUFFER];
    if (!chiedi_al_server(socket_client, indirizzo_server, SALUTO, risposta)) return 0;
    if (strcmp(risposta, "OK") != 0) return 0;
    puts(risposta);

    while (1) {
        printf("Stringa alfanumerica (Invio per terminare): ");
        fflush(stdout);
        if (!leggi_riga(testo)) {
            puts("Stringa troppo lunga.");
            continue;
        }
        if (testo[0] == '\0') return 1;

        int i = 0;
        while (isalnum((unsigned char)testo[i])) i++;
        if (testo[i] != '\0') {
            puts("Inserisci solo lettere e cifre.");
            continue;
        }
        if (!chiedi_al_server(socket_client, indirizzo_server, testo, risposta)) return 0;
        printf("Vocali: ");
        for (i = 0; risposta[i] != '\0'; i++) {
            if (strchr("AEIOU", risposta[i]) != NULL) {
                printf("%c", risposta[i]);
            }
        }
        putchar('\n');
    }
}

int main(void) {
    char nome_server[DIM_BUFFER], riga_porta[DIM_BUFFER], carattere_extra;
    int porta;
    printf("Nome host del server: ");
    fflush(stdout);
    if (!leggi_riga(nome_server) || nome_server[0] == '\0') return EXIT_FAILURE;
    printf("Porta UDP del server: ");
    fflush(stdout);
    if (!leggi_riga(riga_porta) || sscanf(riga_porta, "%5d %c", &porta, &carattere_extra) != 1 ||
        porta < 1 || porta > 65535) {
        puts("Porta non valida.");
        return EXIT_FAILURE;
    }
    if (!avvia_socket()) return EXIT_FAILURE;
    struct hostent *dati_host = gethostbyname(nome_server);
    if (dati_host == NULL || dati_host->h_addrtype != AF_INET) {
        puts("Nome host non risolto.");
        termina_socket();
        return EXIT_FAILURE;
    }
    struct sockaddr_in indirizzo_server = {0};
    indirizzo_server.sin_family = AF_INET;
    indirizzo_server.sin_port = htons((unsigned short)porta);
    struct in_addr *ip_server = (struct in_addr *)dati_host->h_addr_list[0];
    indirizzo_server.sin_addr = *ip_server;
    Socket socket_client = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (socket_client == INVALID_SOCKET) {
        puts("Creazione socket fallita.");
        termina_socket();
        return EXIT_FAILURE;
    }
    int scambio_riuscito = scambia_messaggi(socket_client, &indirizzo_server);
    closesocket(socket_client);
    termina_socket();
    if (!scambio_riuscito) {
        puts("Errore nello scambio con il server.");
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
