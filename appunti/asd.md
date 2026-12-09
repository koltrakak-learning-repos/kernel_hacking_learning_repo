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

## RESET E REFLOG

Per resettare il contenuto dell'albero rispetto a un commit:

- `git reset --hard <hash del commit>`
- vien da se che per resettare rispetto al commit in testa:
    - `git reset --hard` (== `git reset --hard HEAD`)
- per resettare a commit che precedono quello in testa
    - `git reset --hard HEAD~` -> precedente
    - `git reset --hard HEAD~n` -> n posizioni indietro

NB: git reset --hard modifica la storia. I commit successivi a quello a cui ci resettiamo non esisteranno più


Esercizio | Come facciamo a far si che un nuovo branch corrisponda ad un linux 6.15?

- `git reset --hard v6.15`
    - stiamo cancellando tutti i commit dopo il tag v6.15


Facciamo finta di commettere un errore (forse) fatale: volevamo linux 6.16 e non 6.15

- abbiamo però cancellato tutti i commit successivi a quello taggato con 6.15
- Come recuperare questo disastro? Utilizzando i reflog!

Il regflog mantiene la storia delle azioni compute su ogni branch della nostra repo

- sostanzialmente, esiste un refcommit per ogni azione compiuta
    - per visualizzare tali commit: `git reflog`
- NB: sono commit come altri e possiamo quindi anche resettarli, resettando quindi le azioni corrispondenti
    - ci si può poi muovere tra questi refcommit sempre con il comando reset
- eseguendo `git reset <hash_commit_del_reflog>~` possiamo annulare il git reset --hard erroneo, ripristinando così lo stato della nostra repo

## Remotes

Per visualizzare i repo remoti:

- `git remote`
- `git remote -v` -> visualizza info aggiuntive

Per visualizzare i branch remoti

- `git branch -r`

Per aggiungere un repo remoto:

- `git remote add <nome_che_si_vuole_dare_al_repo> <URL del repo>`
- utile per aggiungere una repo locale a github se non la si è clonata


Git fetch

- recupera tutti i commit del mio repository remoto

Possiamo poi settare il nostro stato a quello del repository remoto con

- `git reset --hard <nome dato al repository remoto>/<branch>`
    - praticamente equivale torniamo allo stato successivo a quello di un clone
- immagino che una maniera per mantenere i miei commit locali sia semplicemente quella di spostare il branch con `git branch -f <nome dato al repository remoto>/<branch>`

NB: questa coppia fetch e reset è realizzata in un unico comando chiamato git pull

- con una differenza importante, git pull gestisce anche i merge, conflitti, fast-forward merge, ...
- non sempre questo comportamento è quello che vogliamo, a volte vogliamo solamente riportarci allo stato del remote

Per sincronizzarsi con un branch remoto la cui storia è cambiata, ci sono almeno due opzioni.

- una è utilizzare `git pull`
    - effettua il fetch ed il merge di tutti i commit remoti
    - se il branch locale è identico al branch remoto, a meno dei soli commit nuovi che sono presenti nel branch remoto, allora il git pull si limita ad applicare tutti i commit nuovi, rendendo i due branch identici. 
        - fast forward merge
    - se invece la storia tra branch locale e branch remoto non coincide git pull potrebbe fallire, oppure effettuare un merge tra la storia nel branch locale e quella nel branch remoto

- se non si è sicuri che il merge vada bene, allora è meglio ricorrere a:
    - `git fetch` && `git reset --hard <nome dato al repository remoto>/<branch>`

## Commit di parte delle modifiche

il meccanismo di separazione che c'è tra diff non-stage e diff-staged è tipicamente utilizzato per spezzettare un grosso contributo in tanti commit separati più piccoli

...


`git diff` mostra solo i diff che non sono staged

`git diff --cached` per vedere le diff staged

`git reset` per togliere i file dalla staging area

- comando overloaded ...
- NB: `git restore --staged` sembra essere una soluzione migliore


...

git add -p

- modalità interattiva per formare patch gestendo un hunk alla volta

NB: in questa modalità interattiva è possibile anche modificare le modifiche che stai stageando

- con e parte un editor di testo che ti modifica il tuo cambiamento...
- **...non modifica però il tuo file sorgente! Modifica solo il cambiamento che stai stageando!**
- serve a produrre delle patch da committare

## Spezzare dei commit già creati

Innanzitutto, dobbiamo annullare i commit che vogliamo spezzettare

`git reset HEAD~`

- senza --hard git reset mi cambia la storia (mi toglie i commit)
- ma non mi scarta le mie modifiche -> rimangono come modifiche non staged

A questo punto possiamo spezzettare i nostri cambiamenti con git add -p

### rebase

io posso modificare la storia locale come mi pare

- posso spostare un commit sotto al padre
- posso eliminare un commit in mezzo alla storia
- posso modificare il messaggio di qualsiasi commit
- posso fondere (squash) più commit tra di loro

il comando per fare questo è 

`git rebase -i <padre del commit da cui cominciare a modificare la storia>`

```
metodo più veloce per spezzare dei commit già creati
```

per modificare solamente il commit in testa posso usare 

- git commit --amend
- con git commit --amend -a mi prende anche le modifiche che ho aggiunto adesso

## Creare ed applicare patch

una patch è sostanzialmente una diff salvata in un file

posso creare le patch dai miei commit con `git format-patch <padre del commit da cui voglio partire per creare una patch>`

Le patch vengono create già con un header formato email

- sono già pensate per essere spedite

Per applicare una o più patch `git am <patch>`

- am sta per apply mailbox

se durante l'applicazione della patch sorgono dei conflitti git am fallirà

- usiamo `git am -3 <patch>` 
- se il conflitto è risolvibile, il tool tenterà di risolvere da solo
- altrimenti, starà a noi programmatori decidere se la versione del codice buona è quella nella patch o quella che abbiamo noi nel nostro albero (HEAD)
    - am aggiungerà dei marker nel codice sorgente che segneranno le posizioni dei conflitti
    - noi programmotori dovremo eliminare la versione che non ci interessa del codice e cancellare i marker
    - alternativamente, possiamo anche proporre eliminare entrambe le proposte e scrivere quello che ci pare
