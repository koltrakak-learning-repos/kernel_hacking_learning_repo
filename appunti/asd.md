Fino ora ci siamo concentrati sul codice del kernel: come buildarlo, come modificarlo, e come analizzarlo.

Aldilà dello sviluppo del mio codice, due attività centrali nella vita di un kernel developer sono:

- controllo di versione del codice
- interazione con la comunità

# Git

- git log
    - `--oneline`
    - `-p`
        - mostra i diff di ogni commit (p=patch)
    - `git log <hash_primo_commit>~..<hash_ultimo_commit>`
        - mostra un intervallo di commit
        - NB: ~ significa "padre di"
            - non si capisce come mai ma spesso gli intervalli in git sono esclusivi a sinistra
    - `git log <nome_branch>`
        - mi permette di guardare i commit anche di altri branche senza fare switch/checkout

- git show 
    - mostra tutti i dettagli di un commit
    - a default mostra i dettagli dell'ultimo commit
        - posso anche passare un hash per guardare tutti i dettagli di un commit precedente
        - NB: l'ultimo commit è etichettato con un puntatore che si chiama HEAD

- git tag
    - i tag marchiano le release di linux
    - ogni nuova release viene ufficializzata da torvalds creando un commit che non modifica niente
        - serve solo come commit segnaposto che viene marchiato con un tag con il nome della versione
    - TODO: dato un tag possiamo usare git log e filtrare tutti i commit fino a quel tag
    - TODO: possiamo anche far spuntare tutti i commit che toccano un dato file, o wildcard

- git clean
    - pulisce tutti i file non tracciati
    - parte solo dalla cartella corrente


TODO: come faccio a capire a quale versione del kernel appartiene un commit?

- non mi basta controllare tra quali due tag risiede il commit in considerazione
- vari problemi di linearizzazione causati dalle merge che avvengono dai vari alberi dei mantainer che torvalds pulla durante la merge window

## staging e commit

git distingue tra file modificati non tracciati (untracked) e file modificati pronti per essere modificati

- git add
    - aggiunge file alla staging area
    - `git add .`
        - aggiunge tutto a partire dalla cwd
    - `git add -u`
        - aggiunge tutti i file modificati (non quelli nuovi appena creati) a partire dalla root della git repo 