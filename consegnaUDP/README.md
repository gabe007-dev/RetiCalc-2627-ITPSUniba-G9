# Esonero UDP e DNS – Gruppo G9

Sistema operativo di sviluppo: macOS. Da `consegnaUDP`, compilare e avviare il server:

```sh
cc -std=c99 serverUDP_G9/server.c -o serverUDP_G9/serverUDP
./serverUDP_G9/serverUDP
```

In un secondo terminale, sempre da `consegnaUDP`:

```sh
cc -std=c99 clientUDP_G9/client.c -o clientUDP_G9/clientUDP
./clientUDP_G9/clientUDP
```

Per una prova sullo stesso computer inserire `localhost` e la porta `27015`.
Dopo `OK`, inserire `Rete2026a`: il server restituisce `REtE2026A` e il client mostra `EEA`. Una riga vuota termina il client. Il server continua ad attendere datagrammi.

Il saluto iniziale è `Ciao!`. Il punto esclamativo lo distingue dalle stringhe alfanumeriche. Ogni messaggio occupa un datagramma. Il client accetta fino a 511 caratteri per stringa. Se la ricerca inversa del nome del client fallisce, il server indica che il nome host non è disponibile.

Su Windows con MinGW aggiungere `-lws2_32` alla fine di ciascun comando di compilazione.
