Fino ora ci siamo concentrati sul codice del kernel: come buildarlo, come modificarlo, e come analizzarlo.

Aldilà dello sviluppo del mio codice, due attività centrali nella vita di un kernel developer sono:

- controllo di versione del codice
- interazione con la comunità

# Git

## Log

- git log
    - `--oneline`
    - `--graph`
    - `-p`
        - mostra i diff di ogni commit (p=patch)
    - `git log <hash_primo_commit>~..<hash_ultimo_commit>`
        - mostra un intervallo di commit
            - ~ significa "padre di"
            - non si capisce come mai ma spesso gli intervalli in git sono esclusivi a sinistra
    - `git log <nome_branch>`
        - mi permette di guardare i commit anche di altri branche senza fare switch/checkout

- git show 
    - mostra tutti i dettagli di un commit
    - a default mostra i dettagli dell'ultimo commit
        - posso anche passare un hash per guardare tutti i dettagli di un commit precedente
        - NB: l'ultimo commit è etichettato con un puntatore che si chiama HEAD
            - HEAD is the symbolic name for the currently checked out commit -- it's essentially what commit you're working on top of.
            - HEAD always points to the most recent commit which is reflected in the working tree. Most git commands which make changes to the working tree will start by changing HEAD.
            - Normally HEAD points to a branch name (like bugFix). When you commit, the status of bugFix is altered and this change is visible through HEAD.
    - Per vedere il log ristretto di un solo commit, devo specificare (scomodamente) un intervallo `git log <hash_primo_commit>~..<hash_primo_commit>`

### Tags

Si può associare un tag a ciascun commit, tramite il comando git tag

- i tag marchiano le release di linux
- ogni nuova release viene ufficializzata da torvalds creando un commit che non modifica niente
- serve solo come commit segnaposto che viene marchiato con un tag con il nome della versione

Per stampare tutti i tag in un repository: 

- `git tag`

Dato un tag, possiamo usare git log e filtrare tutti i commit fino a quel tag, eventualmente filtrando anche un certo insieme di file: 

- `git log <tag> [<pattern dei file>]`
- Ad esempio:
    - `git log v5.4` 
        - tutti i log fino a quello etichettato come v5.4
    - `git log v5.4 block/bfq*` 
        - log fino al tag v5.4, solo i commit riguardanti file che risiedono in block/ e iniziano per bfq

Si può creare un branch anche a partire da un tag. In tal caso, il nuovo branch avrà tutti i commit fino al commit etichettato con tale tag, ad esempio:

- `git checkout -b <nome nuovo branch> v5.12`
    - sarà una copia del master, tagliato al commit che ha come tag v5.12

### Esercizio | Come faccio a capire a quale versione del kernel appartiene un commit?

non mi basta cercare nel log controllando tra quali due tag risiede il commit in considerazione

- vari problemi di linearizzazione causati dalle merge che avvengono dai vari alberi dei mantainer che torvalds pulla durante la merge window

Un metodo è il seguente:

- `git log --oneline | egrep "commit message"`
    - trova l'hash del commit, dopodiché
- `git tag --contains <hash>`
    - riporterà tutti i tag per i quali il commit è disponibile. 
    - NB: Di nuovo, non basta cercare il commit nell'output di git log, perché la storia non è lineare.

## Pulizia e aggiunta file

NB: git distingue tra file modificati non tracciati (untracked) e file modificati pronti per essere modificati

- git add
    - aggiunge file alla staging area
    - `git add .`
        - aggiunge tutto a partire dalla cwd
    - `git add -u`
        - aggiunge tutti i file modificati (non quelli nuovi appena creati) a partire dalla root della git repo 

- git clean
    - pulisce tutti i file non tracciati
    - parte solo dalla cartella corrente

- git diff
    - per controllare cosa c'è di diverso nella cartella di lavoro rispetto al commit su cui vi trovate

...

come facciamo a far si che il nostro nuovo branch corrisponda ad un linux 6.15

- `git reset --hard v6.15`
    - stiamo cancellando tutti i commit dopo il tag v6.15
- `git reset --hard` == `git reset --hard HEAD`
    - cancella tutto fino all'ultimo commit
- `git reset --hard HEAD~`
    - cancella tutto fino al commit precedente all'ultimo
- `git reset --hard HEAD~n`
    - cancella tutto fino a n commit precedenti all'ultimo

...

git reflog

- mantiene la storia delle azioni
- sono commit come altri e possiamo quindi anche resettarli

NB: usare il reflog ci può salvare la vita

- ad esempio, facciamo finta di aver resettato fino alla 6.15 ma poi scopriamo che ci serve la 6.16
- con `git reset <hash_commit_del_reflog>~` permette di annulare il git reset --hard erroneo e possiamo recuparare

## remotes

git remote

...

git fetch

- recupera tutti i commit del mio repository remoto
- git reset --hard remote/master allinea la mia repo con i commit del mio remote
- NB: questa coppia fetch e reset è realizzata in un unico comando chiamato git pull
    - con una differenza importante, git pull gestisce anche i merge, conflitti, fast-forward merge, ...
    - non sempre questo comportamento è quello che vogliamo, a volte vogliamo solamente riportarci allo stato del remote
