#include "../tcp_comune.h"

/* Ogni parola della riga deve contenere un solo intero. */
static int leggi_tre_interi(char *riga, int numeri[3]) {
    const char *separatori = " \t\r\n";
    char *parola = strtok(riga, separatori);

    for (int i = 0; i < 3; i++) {
        long long numero;
        char extra;
        if (parola == NULL || strlen(parola) > 11) {
            return 0;
        }
        if (sscanf(parola, "%lld%c", &numero, &extra) != 1) {
            return 0;
        }
        if (numero < INT_MIN || numero > INT_MAX) {
            return 0;
        }
        numeri[i] = (int)numero;
        parola = strtok(NULL, separatori);
    }
    return parola == NULL;
}

static void gestisci_client(Socket client) {
    if (!invia_riga(client, SALUTO "\n")) {
        return;
    }

    char riga[DIM_BUFFER];
    while (ricevi_riga(client, riga)) {
        int numeri[3];
        if (!leggi_tre_interi(riga, numeri)) {
            if (!invia_riga(client, "Scrivi tre interi separati da spazi.\n")) {
                return;
            }
            continue;
        }

        long long risultato = (long long)numeri[0] + numeri[1] - numeri[2];
        printf("la somma di %d+%d-%d=%lld\n",
               numeri[0], numeri[1], numeri[2], risultato);
        fflush(stdout);

        if (risultato == 100) {
            invia_riga(client, "QUIT\n");
            return;
        }
        snprintf(riga, sizeof riga, "%lld\n", risultato);
        if (!invia_riga(client, riga)) {
            return;
        }
    }
}

int main(void) {
    if (!avvia_socket()) {
        puts("Errore nell'avvio delle socket.");
        return EXIT_FAILURE;
    }

    Socket ascolto = socket(PF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (ascolto == SOCKET_NON_VALIDA) {
        puts("Creazione della socket fallita.");
        termina_socket();
        return EXIT_FAILURE;
    }

    struct sockaddr_in indirizzo = {0};
    indirizzo.sin_family = AF_INET;
    indirizzo.sin_addr.s_addr = htonl(INADDR_ANY);
    indirizzo.sin_port = htons(PORTA_SERVER);

    if (bind(ascolto, (struct sockaddr *)&indirizzo, sizeof indirizzo) < 0 ||
        listen(ascolto, 6) < 0) {
        puts("Impossibile mettere il server in ascolto.");
        closesocket(ascolto);
        termina_socket();
        return EXIT_FAILURE;
    }

    printf("Server in ascolto sulla porta %d\n", PORTA_SERVER);
    fflush(stdout);
    while (1) {
        struct sockaddr_in remoto;
        LunghezzaIndirizzo lunghezza = sizeof remoto;
        Socket client = accept(ascolto, (struct sockaddr *)&remoto, &lunghezza);
        if (client == SOCKET_NON_VALIDA) {
            puts("Errore in accept.");
            break;
        }

        printf("Connesso con il client il cui IP: %s\n", inet_ntoa(remoto.sin_addr));
        gestisci_client(client);
        closesocket(client);
    }

    closesocket(ascolto);
    termina_socket();
    return EXIT_FAILURE;
}
