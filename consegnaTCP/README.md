Esonero TCP - Gruppo G9

Il progetto è stato sviluppato e provato su macOS.
Client e server usano `tcp_comune.h` dalla cartella `consegnaTCP`.
I messaggi sono righe di testo terminate da `\n`.

Da Terminale entra nella cartella consegnaTCP. Compila e avvia il server:

    cc -std=c99 serverTCP_G9/server.c -o serverTCP_G9/serverTCP
    ./serverTCP_G9/serverTCP

Apri un secondo Terminale nella stessa cartella. Compila e avvia il client:

    cc -std=c99 client-TCP_G9/client.c -o client-TCP_G9/clientTCP
    ./client-TCP_G9/clientTCP

Nel client inserisci 127.0.0.1 come indirizzo e 27015 come porta. Dopo il messaggio «connessione avvenuta», prova a scrivere 10 20 5. Il server risponde 25 e puoi inserire altri numeri. Se scrivi 60 50 10, la risposta è QUIT: il client si chiude e il server rimane in ascolto.
