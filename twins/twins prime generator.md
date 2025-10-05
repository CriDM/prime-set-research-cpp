Progetto 1 Analisi matematica

Generazione di numeri primi gemelli

1. Cenni teorici

La definizione di numeri primi si riferisce a numeri interi che possiedono esattamente due divisori distinti: 1 e il numero stesso. I numeri primi gemelli sono una particolare coppia di numeri primi (p e q) caratterizzati dalla relazione p = q + 2.
Per la generazione dei numeri primi gemelli, si sfrutta una caratteristica specifica dei numeri primi, i quali sono sempre esprimibili come 6k ± 1, ad eccezione di 2 e 3.
Introdurremo gli insiemi A e B, composti rispettivamente dagli elementi di forma 6k - 1 e 6k + 1, con k ∈ ℕ. Tuttavia, va notato che questi insiemi non contengono esclusivamente numeri primi, ma anche numeri composti, come i multipli di 5 e altri ancora.
Al fine di eliminare tali elementi non desiderati, si implementano delle regole di selezione. Dall'insieme A, vengono esclusi gli elementi dell'insieme A- con forma (6i - 1)(6j + 1), dove i e j sono numeri naturali. Allo stesso modo, dall'insieme B, si eliminano gli elementi dell'insieme B- con forma (6i - 1)(6j - 1) o (6i + 1)(6j + 1), sempre con i e j appartenenti ai numeri naturali.
Interessante notare è che nell'insieme B- troviamo due modalità di generazione degli elementi, dovute alla simmetria di tale forma (6i±1)(6j±1). Di conseguenza, solo una "metà" della matrice viene effettivamente utilizzata per entrambe le regole di selezione.

2. Progettazione dell'algoritmo

Iniziamo il processo mediante la generazione degli elementi che costituiscono le matrici relative alle regole di selezione. Successivamente, stabiliamo due funzioni atte alla verifica dell'appartenenza di un dato numero a una delle matrici indicate.

Procediamo pertanto con la generazione dei due tipi di numeri, numA appartenente ad A e numB appartenente a B. Ad ogni iterazione, esamineremo se almeno uno tra questi due numeri è incluso nelle matrici di esclusione A- e B-. Qualora individuiamo una corrispondenza, la coppia di numeri sarà scartata; al contrario, sarà inserita nel vettore finale.

3. Problematiche dell'algoritmo proposto.

Con l'implementazione attuale (utilizzando matrici di dimensioni 800x800), è stato possibile generare numeri primi fino a 23995. Al di là di tale valore, si sono iniziati a osservare nella sequenza anche i multipli di 5 e successivi. Le regole di selezione adottate permettono l'eliminazione solo parziale dei numeri composti generati. Ciò è dovuto alla limitazione dimensionale delle matrici utilizzate, poiché mano a mano che si procede nella sequenza, i numeri primi diventano sempre più rari mentre i numeri composti diventano predominanti.


100 - 431
200 - 782 
300 - 1117
400 - 1437
500 - 1753
600 - 2064
700 - 2367
800 - 2665



DIM: 100
Yes: 2665
No: 1730

DIM: 200
Yes: 2665
No: 986

DIM: 300
Yes: 2665
No: 622

DIM: 400
Yes: 2665
No: 413

DIM: 500
Yes: 2665
No: 267

DIM: 600
Yes: 2665
No: 142

DIM: 700
Yes: 2665
No: 71

DIM: 800
Yes: 2665
No: 0




