# Informatica per l'Ingegneria - Esercizi

Questa repository contiene gli esercizi svolti durante il Corso M dell'insegnamento di Informatica per l'Ingegneria.

## Contenuti

I contenuti sono organizzati in due cartelle:

* **Esercizi**: gli esempi svolti a lezione, suddivisi per anno accademico e, al loro interno, per argomento;
* **Esercitazioni**: problemi applicativi, ciascuno con la propria traccia, la soluzione commentata e il codice sorgente in C.

La struttura è riportata di seguito.

```
.
|-- Esercizi
|   |-- 2025-2026
|   |   |-- 01 - Hello, World
|   |   |-- 02 - Moduli
|   |   |-- 03 - Ambito
|   |   |-- 04 - Operatori
|   |   |-- 05 - Array
|   |   |-- 06 - Algoritmi (base)
|   |   |-- 07 - Puntatori
|   |   |-- 08 - I-O e file
|   |   |-- 09 - Struct e Union
|   |   └-- 10 - Algoritmi (avanzati)
|   └-- 2026-2027
|       |-- Array
|       └-- esercitazione_2_12.c
└-- Esercitazioni
    |-- Esercitazione 1    Vettori pari/dispari, ordinamento e ricerca
    |-- Esercitazione 2    Libretto universitario e voto di laurea
    |-- Esercitazione 3    Sparticonto
    |-- Esercitazione 4    Sensore di temperatura e anomaly detection
    |-- Esercitazione 5    Allerta per i silos di grano
    |-- Esercitazione 6    Qualifiche di un Gran Premio
    |-- Esercitazione 7    Sensori di carico di un ponte
    └-- Esercitazione 8    Braccio robotico
```

Ogni cartella delle esercitazioni contiene:

* `traccia.md`: il testo della traccia e la soluzione commentata;
* `esercitazione_N.c`: il codice sorgente della soluzione (per l'Esercitazione 2 sono presenti una versione base e una versione avanzata, basata su `struct`);
* `Esercitazione N.fprg`: il diagramma di flusso in [Flowgorithm](http://www.flowgorithm.org/), ove disponibile (Esercitazioni 1, 2 e 6).

## Convenzioni

Nel codice sorgente delle `Esercitazioni` e degli `Esercizi/2025-2026`:

* le funzioni sono scritte in `snake_case` (ad esempio, `calcola_media`);
* le variabili sono scritte in `camelCase` (ad esempio, `votoLaurea`);
* le costanti sono definite mediante `#define` e scritte in maiuscolo (ad esempio, `VOTO_MAX`);
* ogni funzione è documentata da una docstring (`@brief`, `@param`, `@return`).

## Manutentori

* Angelo Cardellicchio
