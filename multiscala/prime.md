Progetto 2 Analisi matematica

Generazione di numeri primi

1. Definizione del problema affrontato 

I numeri primi sono numeri interi che possiedono esattamente due divisori distinti: 1 e il numero stesso.

La generazione e la distribuzione dei numeri primi sono state questioni fondamentali in matematica per oltre due secoli, con applicazioni rilevanti non solo in matematica pura, ma anche in campi come la tecnologia dell'informazione e la sicurezza delle informazioni. Il problema principale consiste nel determinare un metodo efficiente per generare numeri primi e comprendere la loro distribuzione all'interno dell'insieme dei numeri naturali.

Per la generazione dei numeri primi, si sfrutta una caratteristica specifica di tali numeri, i quali sono sempre esprimibili come 6k ± 1 (αk - p), ad eccezione di 2 e 3.
Introdurremo gli insiemi A e B, composti rispettivamente dagli elementi di forma 6k - 1 e 6k + 1, con k ∈ ℕ. Tuttavia, va notato che questi insiemi non contengono esclusivamente numeri primi, ma anche numeri composti, come i multipli di 5 e altri ancora.

La letteratura ha mostrato che i numeri primi possono essere visti come elementi di strutture più complesse, come poligoni multifrattali basati su esagoni. Questo approccio multiscala non solo fornisce un metodo per generare nuovi primi in modo deterministico, ma riduce anche lo spazio di ricerca necessario, rendendo il processo più efficiente​​.

Per risolvere il problema della generazione dei numeri primi in modo efficiente, possiamo adottare un approccio multifrattale e multiscala. Questo metodo si basa su una rappresentazione minimalista dei numeri naturali e sull'uso di regole di selezione per identificare i numeri primi.

Progettazione dell'algoritmo

L'approccio multiscala per la generazione dei numeri primi si basa su iterazioni successive che riducono progressivamente lo spazio di ricerca. Invece di considerare solo i numeri nella forma 6𝑘±1, si considerano forme più complesse come 30k±a, 210k±a, e così via, dove a sono numeri primi. Ogni livello successivo elimina ulteriori numeri composti.

Ecco una panoramica delle scale utilizzate:

- Prima Scala (Modulo 6): Si considerano i numeri nella forma 6k±1, che riduce immediatamente la ricerca ai candidati numeri primi esclusi i multipli di 2 e 3.

- Seconda Scala (Modulo 30): Utilizza il prodotto dei primi tre numeri primi (2, 3, 5) per formare la scala 30, esaminando i numeri nella forma 30k±a dove 𝑎 sono i numeri primi minori di 30.

- Terza Scala (Modulo 210): Si utilizza il prodotto dei primi quattro numeri primi (2, 3, 5, 7), formando la scala 210 e considerando i numeri nella forma 210k±a.

Questi passaggi iterativi continuano, e ad ogni iterazione si eliminano ulteriori multipli di numeri primi già considerati. Ogni nuovo livello di scala diminuisce il numero di candidati, mantenendo solo quelli che non sono divisibili per i numeri primi delle scale precedenti.

2. Progettazione dell'algoritmo

Possiamo notare che il nostro problema è ricorsivo.
Iniziamo definendo su quanti livelli il nostro algoritmo deve lavorare e ponendo come base ricorsiva il livello 1.





Problema afforntato
metodologia utilizzata
codice

---

librerie numeri grandi
gmath
cresco enea

quanto tempo impiega (per i vari livelli grafico)

int mpz_probab_prime_p (const mpz t n, int reps) [Function] Determine whether n is prime. Return 2 if n is definitely prime, return 1 if n is probably prime (without being certain), or return 0 if n is definitely non-prime. This function performs some trial divisions, a Baillie-PSW probable prime test, then reps-24 Miller-Rabin probabilistic primality tests. A higher reps value will reduce the chances of a non-prime being identified as “probably prime”. A composite number will be identified as a prime with an asymptotic probability of less than 4−reps. Reasonable values of reps are between 15 and 50. GMPversions up to and including 6.1.2 did not use the Baillie-PSW primality test. In those older versions of GMP, this function performed reps Miller-Rabin tests.

Level of generation: 1
Size of prime set genereted: 11
Max prime generated: 21
Time: 1 milliseconds

---

Level of generation: 2
Size of prime set genereted: 48
Max prime generated: 181
Time: 1 milliseconds

---

Level of generation: 3
Size of prime set genereted: 256
Max prime generated: 2039
Time: 3 milliseconds

---

Level of generation: 4
Size of prime set genereted: 2332
Max prime generated: 27253
Time: 5 milliseconds

---

Level of generation: 5
Size of prime set genereted: 28742
Max prime generated: 480299
Time: 42 milliseconds

---

Level of generation: 6
Size of prime set genereted: 414641
Max prime generated: 9188639
Time: 600 milliseconds

---

Level of generation: 7
Size of prime set genereted: 7532393
Max prime generated: 213393077
Time: 12958 milliseconds

