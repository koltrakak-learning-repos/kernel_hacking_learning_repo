fare sistemi operativi ad altre prestazioni ma anche predicibili / deterministici

predicibili e deterministici dato che si occupano di sistemi operativi per: avionica, treni, operazioni chirurgiche a distanza, ...

molto importante affidabilità e compartimentalizzazione degli errori, per questo motivo anche direzioni microkernel

la domanda di base di un microkernel è `di che cosa ho veramente bisogno in kernel space?`

...

il microkernel non fa realmente lavoro

il microkernel fornisce tutte le primitive/servizi strettamente necessarie per collegare applicazioni che fanno lavoro tra di loro




---

domande:

- ci sono problemi nel cercare di incastrare un interfaccia posix quando si fanno praticamente sempre ipc call
    - open == ipc fa strano
- sembra che supportiate parecchi programmi, dato che supportate parecchio POSIX
    - non mi è chiaro a questo punto come mai sarebbe difficile supportare alcuni programmi mentre altri no
    - c'è qualcosa che fate fatica a supportare ma che vorreste farlo?
- 