# Generazione dei numeri primi con algoritmo multiscala

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENSE)

Progetto di Analisi Matematica: generazione e sanificazione di insiemi di numeri primi tramite un approccio multiscala e multithreaded in C++.

## Scopo del progetto

Questo lavoro implementa e sperimenta un algoritmo multiscala per generare insiemi di numeri primi in modo efficiente, riducendo progressivamente lo spazio di ricerca mediante regole derivate dai prodotti dei primi piccoli (scale). L'implementazione sfrutta la libreria GMP per operare con numeri grandi, e il multithreading per parallelizzare la generazione e la verifica.

Il progetto nasce in ambito universitario con obiettivi didattici e di ricerca: mostrare come tecniche matematiche (analisi multiscala) possano essere combinate con ingegneria del software (C++ moderno, thread, GMP) per produrre insiemi di numeri primi su più livelli di scala.

## Idee chiave e metodo

- Rappresentazione multiscala: i numeri candidati sono espressi nella forma p*{i,j} = (\prod*{t=1}^m p_t) k - p_i, dove si usano prodotti dei primi iniziali per creare "scale" (es. modulo 6, 30, 210, ...). Ogni livello elimina molti composti e mantiene solo candidati che non sono divisibili per i primi usati nei livelli precedenti.
- Generazione ricorsiva: la funzione `generatePrime` costruisce ricorsivamente nuovi candidati a partire da generatori (vettore di primi base), moltiplicando e combinando i termini per ottenere la nuova lista di candidati per il livello successivo.
- Sanificazione (filtering): la funzione `sanitize` divide il set candidato in parti e usa thread per verificare la primalità con la funzione `mpz_probab_prime_p` di GMP. Per numeri probabilmente primi si applicano regole aggiuntive (criblo di Eratostene sui piccoli divisori) prima di accettarli.
- Parallelismo: sia la generazione che la sanificazione sono parallele: si avviano thread che processano segmenti diversi e salvano i risultati su file nella cartella `multiscala/primeSet/`.
- Numeri grandi: l'uso della GMP (GNU Multiple Precision) permette di manipolare interi di grandezza arbitraria e di eseguire i test di primalità in modo efficiente.

## Algoritmi principali (riepilogo)

- generatePrime(prime, generator, level, maxLevel, k=1)

  - Moltiplica gli elementi del generatore per ottenere la costante `a` del livello.
  - Avvia un primo thread per generare i primi a partire da `a` e concatena i risultati.
  - Avvia thread aggiuntivi per gli altri elementi generati dal livello.
  - Se `level < maxLevel` richiama ricorsivamente `generatePrime` sul set risultante dopo aver rimosso multipli di piccoli primi.
  - Riorganizza l'ordine dei vettori per costruire il set finale.

- sanitize(prime)

  - Costruisce le "regole" di Eratostene (i piccoli divisori da usare come filtri).
  - Divide il vettore di numeri candidati in parti e avvia thread che chiamano `threadSanization`.
  - Ogni thread usa `mpz_probab_prime_p` per decidere: sicuramente primo / probabilmente primo / non primo; in caso di probabilità usa controlli addizionali.
  - Combina i risultati in un nuovo vettore `newPrime` con i numeri verificati.

- rimozione di multipli: funzione `removeMultiple` che filtra dai candidati i multipli di un dato primo base.

## Struttura del repository

- `multiscala/prime.cpp` — codice principale dell'algoritmo multiscala e funzioni di thread.
- `multiscala/prime.md`, `multiscala/py.md` — documentazione e appunti (uniti in questo README).
- `multiscala/primeSet/` — output generati (file `*prime.txt`) contenenti i primi trovati per ogni sottoinsieme/scala.
- `twins/twins prime generator.cpp` — generatore per coppie di primi gemelli (twin primes).
- `docs/` — documenti PDF e risultati (grafici, tabelle) prodotti per la relazione.
- `result/prime set.pdf` — PDF con la tabella dei risultati e il grafico dell'andamento.

## Risultati (estratto dalla relazione)

I test sono stati eseguiti su vari livelli di generazione; la tabella seguente riporta il numero di primi generati, il più grande e il tempo di esecuzione misurato (ms) per ogni livello:

- Livello 1: # primi generati = 11, Numero primo più grande = 21, Tempo (ms) = 1
- Livello 2: # primi generati = 48, Numero primo più grande = 181, Tempo (ms) = 1
- Livello 3: # primi generati = 256, Numero primo più grande = 2039, Tempo (ms) = 3
- Livello 4: # primi generati = 2 332, Numero primo più grande = 27253, Tempo (ms) = 5
- Livello 5: # primi generati = 28 742, Numero primo più grande = 480299, Tempo (ms) = 42
- Livello 6: # primi generati = 414 641, Numero primo più grande = 9 188 639, Tempo (ms) = 600
- Livello 7: # primi generati = 7 532 393, Numero primo più grande = 213 393 077, Tempo (ms) = 12 958

Il grafico nella relazione mostra un adattamento quadratico dei tempi in funzione del numero di primi generati, con fit:

y = 3.89e-11 x^2 + 1.43e-03 x + 1.44e+00

Questo indica che, per i dati misurati, la crescita del tempo di calcolo segue approssimativamente un andamento sovra-lineare (qui approssimato da un polinomio di secondo grado), dovuto alle operazioni costose su numeri grandi e alla complessità del filtraggio.

> Nota: i numeri e i tempi sopra sono estratti dalla relazione presente in `result/prime set.pdf` ([Relazione completa](result/prime-set.pdf)).

Relazione completa (tabella e grafici): [result/prime-set.pdf](result/prime-set.pdf)

## Tecnologie e dipendenze

- Linguaggio: C++ (standard moderno, compatibile con C++11/14/17 a seconda del codice)
- Librerie: GMP e GMPXX (per interi di precisione arbitraria e test di primalità)
- Threading: `std::thread`, `std::mutex` per sincronizzazione minima
- Build/test: compilatore `g++` (nelle prove è stato usato `g++-13` su macOS)

Requisiti sul sistema (macOS / Linux):

- g++ (consigliato g++-13 o una versione recente)
- GMP installato (es. `brew install gmp` su macOS, oppure `apt install libgmp-dev libgmpxx4ldbl` su Debian/Ubuntu)

## Compilazione e esecuzione

Esempi di comandi da Terminale (zsh / bash). Questi comandi compilano i sorgenti collegando GMP e abilitando il supporto per i thread.

Compilare l'eseguibile per l'algoritmo multiscala:

```bash
# dalla cartella del progetto
g++-13 -std=c++17 -O3 multiscala/prime.cpp -o multiscala/prime -lgmp -lgmpxx -pthread
```

Compilare l'eseguibile per il generatore di twin primes:

```bash
g++-13 -std=c++17 -O3 "twins/twins prime generator.cpp" -o twins/twins_generator -lgmp -lgmpxx -pthread
```

Se `g++-13` non è disponibile, sostituire con `g++` (verificare la versione). Su macOS con Homebrew potrebbe essere necessario fornire i flag `-I` e `-L` per trovare le librerie GMP, ad esempio:

```bash
# esempio alternativo su macOS con Homebrew
g++ -std=c++17 -O3 multiscala/prime.cpp -o multiscala/prime -I/usr/local/include -L/usr/local/lib -lgmp -lgmpxx -pthread
```

Eseguire l'applicazione (dalla root del progetto):

```bash
# esempio: esegui il generatore multiscala
./multiscala/prime

# esegui il generatore di twin primes
./twins/twins_generator
```

Output e file generati: i file di output vengono scritti nella cartella `multiscala/primeSet/` (es. `0prime.txt`, `1prime.txt`, ...). I file contengono i numeri primi trovati suddivisi per sottoinsiemi/thread.

## Suggerimenti e note pratiche

- Per sperimentare con livelli massimi diversi modificare la costante `MaxLevel` definita in `multiscala/prime.cpp`.
- Per testare la scalabilità provare a modificare il numero di suddivisioni (`divide` nel codice) per cambiare il grado di parallelismo.
- Prestare attenzione alla memoria: livelli elevati generano molti candidati e file di output molto grandi.
- Per riprodurre i risultati della relazione controllare `result/prime-set.pdf` e i file nella cartella `multiscala/primeSet/`.

## Possibili sviluppi futuri

- Ottimizzare il bilanciamento dei thread (work-stealing o thread-pool) per migliorare l'efficienza.
- Integrare test deterministici di primalità (es. APR-CL, AKS) per conferma definitiva sui numeri molto grandi, oppure usare test probabilistici con parametri più stringenti.
- Esportare risultati in formato CSV o JSON e aggiungere script Python per analisi e visualizzazioni riproducibili.
- Aggiungere unit test automatici e un piccolo harness di benchmark.

## Licenza

Questo progetto è rilasciato sotto licenza MIT. Vedi il file `LICENSE` nella root del repository per i dettagli.