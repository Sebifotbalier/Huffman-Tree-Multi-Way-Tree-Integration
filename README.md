# README - Tema 2 SDA

## Descriere generala

Aceasta tema implementeaza un arbore Huffman binar care poate fi extins cu arbori multicai pentru noduri specifice. Codul este capabil sa construiasca arborele, sa afiseze nivelurile, sa decodeze/codifice mesaje in functie de structura lui, sa determine frunzele dintr-un subarbore determinat de un LCA, precum si sa calculeze distanta dintre doua noduri (indiferent daca sunt in arborele principal sau intr-un arbore multicai).

## Modul de rulare

./tema2 -cX fisier_intrare fisier_iesire


Unde `-cX` este una dintre: `-c1`, `-c2`, `-c3`, `-c4`, `-c5`.

## Fisiere incluse

* `tema2.c` - sursa principala
* `Makefile` - pentru compilare
* `README.md` - explicatii detaliate

## Structuri de date utilizate

### `struct Nod`

Reprezinta un nod al arborelui binar. Contine:

* `frecventa`: frecventa asocierii simbolului
* `nume`: numele frunzei sau concatenarea simbolurilor
* `stanga` si `dreapta`: pointeri la subarbori
* `radacina_multi`: pointer catre arbore multicai atasat (daca e cazul)

### `struct NodMulti`

Reprezinta un nod intr-un arbore multicai:

* `frecventa`: frecventa
* `nume`: identificatorul nodului
* `copii`: vector de pointeri catre copii
* `nr_copii`: numarul de copii

### `HeapMinim`

Folosim un heap minim pentru constructia arborelui Huffman.

## Explicatii functii importante

### `creaza_nod(...)`

Creeaza un nod binar, aloca dinamic memoria pentru `nume`, seteaza legaturile spre `stanga` si `dreapta`.

### `compara_noduri(...)`

Compara doua noduri mai intai dupa frecventa, apoi lexicografic.

### `reorganizeaza_sus` si `reorganizeaza_jos`

Operatiile clasice de `heapify` pentru a mentine proprietatea de heap minim.

### `insereaza_in_heap` / `extrage_minimul`

Insereaza/extrage noduri din heap, folosind `heapify` sus sau jos.

### `construieste_arbore`

Construieste arborele Huffman folosind heap-ul. Combina recursiv cele mai mici doua noduri pana ramane un singur nod - radacina.

### `afiseaza_pe_niveluri`

Afiseaza arborele pe niveluri (BFS). Coada e implementata static printr-un array.

### `decodifica`

Parcurge arborele in functie de coduri binare citite, revenind la radacina la fiecare cuvant decodat.

### `gaseste_calea`

Gaseste calea binara de la radacina pana la o frunza cu numele dat.

### `codifica`

Foloseste `gaseste_calea` pentru fiecare cuvant dat si scrie codul binar asociat.

### `colecteaza_frunze`

Salveaza toate frunzele unui subarbore (folosit pentru LCA).

### `e_in_lista`

Verifica daca un `nume` este in lista de frunze data.

### `gaseste_lca_strict`

Gaseste cel mai apropiat stramos comun al unor frunze date.
Foloseste DFS pentru a intalni toate frunzele dorite si a intoarce nodul care le contine pe toate.

### `dfs_toate_frunzele`

Parcurgere DFS pentru a afisa frunzele dintr-un subarbore dat, separate prin spatii.

### `transmite`

Executa cerinta 4: identifica LCA pentru un set de frunze si afiseaza toate frunzele sub acest nod.

### `creaza_nod_multi`

Creeaza noduri pentru arborii multicai.

### `gaseste_nod_dupa_nume`, `gaseste_nod_multi_dupa_nume`

Functii recursive pentru a cauta un nod in arborele binar sau multicai.

### `ataseaza_multi_arbori`

Construieste arborii multicai conform inputului si le leaga la nodurile din arborele principal.

### `gaseste_adancime_in_arbore`, `gaseste_adancime_in_multi`

Calculeaza adancimea unui nod si salveaza pointerul spre el, daca este gasit.

### `gaseste_in_toti_multi`

Cauta un nod in toti arborii multicai atasati nodurilor arborelui principal.

### `distanta_intre`

Cerinta 5. Calculeaza distanta dintre doua noduri din arbore (sau din arborii multicai). Are grija de toate cazurile posibile:

* ambele in arbore binar
* unul in arbore binar, altul in multicai
* ambele in multicai (posibil din arbori diferiti)

### `elibereaza_arbore`, `elibereaza_multi_arbore`, `elibereaza_toti_multi`

Elibereaza memoria alocata pentru toate structurile, recursiv.

### `main`

Controleaza executia in functie de argumentul `-cX`. Fiecare caz citeste inputul, construieste arborele, apeleaza functiile relevante si in final elibereaza memoria.

student@SebiPC:~/Tema2_SDA$ ./run_tests.sh 
Încep rularea testelor cu punctaj și Valgrind...
======================================
Cerința 1 (punctaj total: 30)
======================================
[OK] 00_task1 +1.6666 (Valgrind clean)
[OK] 01_task1 +1.6666 (Valgrind clean)
[OK] 02_task1 +1.6666 (Valgrind clean)
[OK] 03_task1 +1.6666 (Valgrind clean)
[OK] 04_task1 +1.6666 (Valgrind clean)
[OK] 05_task1 +1.6666 (Valgrind clean)
[OK] 06_task1 +1.6666 (Valgrind clean)
[OK] 07_task1 +1.6666 (Valgrind clean)
[OK] 08_task1 +1.6666 (Valgrind clean)
[OK] 09_task1 +1.6666 (Valgrind clean)
[OK] 10_task1 +1.6666 (Valgrind clean)
[OK] 11_task1 +1.6666 (Valgrind clean)
[OK] 12_task1 +1.6666 (Valgrind clean)
[OK] 13_task1 +1.6666 (Valgrind clean)
[OK] 14_task1 +1.6666 (Valgrind clean)
[OK] 15_task1 +1.6666 (Valgrind clean)
[OK] 16_task1 +1.6666 (Valgrind clean)
[OK] 17_task1 +1.6666 (Valgrind clean)
--- Cerința 1: 30.00 puncte din maxim 30 (teste: 18/18) ---

======================================
Cerința 2 (punctaj total: 20)
======================================
[OK] 00_task2 +1.1111 (Valgrind clean)
[OK] 01_task2 +1.1111 (Valgrind clean)
[OK] 02_task2 +1.1111 (Valgrind clean)
[OK] 03_task2 +1.1111 (Valgrind clean)
[OK] 04_task2 +1.1111 (Valgrind clean)
[OK] 05_task2 +1.1111 (Valgrind clean)
[OK] 06_task2 +1.1111 (Valgrind clean)
[OK] 07_task2 +1.1111 (Valgrind clean)
[OK] 08_task2 +1.1111 (Valgrind clean)
[OK] 09_task2 +1.1111 (Valgrind clean)
[OK] 10_task2 +1.1111 (Valgrind clean)
[OK] 11_task2 +1.1111 (Valgrind clean)
[OK] 12_task2 +1.1111 (Valgrind clean)
[OK] 13_task2 +1.1111 (Valgrind clean)
[OK] 14_task2 +1.1111 (Valgrind clean)
[OK] 15_task2 +1.1111 (Valgrind clean)
[OK] 16_task2 +1.1111 (Valgrind clean)
[OK] 17_task2 +1.1111 (Valgrind clean)
--- Cerința 2: 20.00 puncte din maxim 20 (teste: 18/18) ---

======================================
Cerința 3 (punctaj total: 20)
======================================
[OK] 00_task3 +1.1111 (Valgrind clean)
[OK] 01_task3 +1.1111 (Valgrind clean)
[OK] 02_task3 +1.1111 (Valgrind clean)
[OK] 03_task3 +1.1111 (Valgrind clean)
[OK] 04_task3 +1.1111 (Valgrind clean)
[OK] 05_task3 +1.1111 (Valgrind clean)
[OK] 06_task3 +1.1111 (Valgrind clean)
[OK] 07_task3 +1.1111 (Valgrind clean)
[OK] 08_task3 +1.1111 (Valgrind clean)
[OK] 09_task3 +1.1111 (Valgrind clean)
[OK] 10_task3 +1.1111 (Valgrind clean)
[OK] 11_task3 +1.1111 (Valgrind clean)
[OK] 12_task3 +1.1111 (Valgrind clean)
[OK] 13_task3 +1.1111 (Valgrind clean)
[OK] 14_task3 +1.1111 (Valgrind clean)
[OK] 15_task3 +1.1111 (Valgrind clean)
[OK] 16_task3 +1.1111 (Valgrind clean)
[OK] 17_task3 +1.1111 (Valgrind clean)
--- Cerința 3: 20.00 puncte din maxim 20 (teste: 18/18) ---

======================================
Cerința 4 (punctaj total: 25)
======================================
[OK] 00_task4 +1.4705 (Valgrind clean)
[OK] 01_task4 +1.4705 (Valgrind clean)
[OK] 02_task4 +1.4705 (Valgrind clean)
[OK] 03_task4 +1.4705 (Valgrind clean)
[OK] 04_task4 +1.4705 (Valgrind clean)
[OK] 05_task4 +1.4705 (Valgrind clean)
[OK] 06_task4 +1.4705 (Valgrind clean)
[OK] 07_task4 +1.4705 (Valgrind clean)
[OK] 08_task4 +1.4705 (Valgrind clean)
[OK] 09_task4 +1.4705 (Valgrind clean)
[OK] 10_task4 +1.4705 (Valgrind clean)
[OK] 11_task4 +1.4705 (Valgrind clean)
[OK] 12_task4 +1.4705 (Valgrind clean)
[OK] 13_task4 +1.4705 (Valgrind clean)
[OK] 14_task4 +1.4705 (Valgrind clean)
[OK] 15_task4 +1.4705 (Valgrind clean)
[OK] 16_task4 +1.4705 (Valgrind clean)
--- Cerința 4: 25.00 puncte din maxim 25 (teste: 17/17) ---

======================================
Cerința 5 (punctaj total: 20)
======================================
[OK] 00_task5 +1.5384 (Valgrind clean)
[OK] 01_task5 +1.5384 (Valgrind clean)
[OK] 02_task5 +1.5384 (Valgrind clean)
[OK] 03_task5 +1.5384 (Valgrind clean)
[OK] 04_task5 +1.5384 (Valgrind clean)
[OK] 05_task5 +1.5384 (Valgrind clean)
[OK] 06_task5 +1.5384 (Valgrind clean)
[OK] 07_task5 +1.5384 (Valgrind clean)
[OK] 08_task5 +1.5384 (Valgrind clean)
[OK] 09_task5 +1.5384 (Valgrind clean)
[OK] 10_task5 +1.5384 (Valgrind clean)
[OK] 11_task5 +1.5384 (Valgrind clean)
[OK] 12_task5 +1.5384 (Valgrind clean)
--- Cerința 5: 20.00 puncte din maxim 20 (teste: 13/13) ---

======================================
Scor total: 115.00 puncte din 115.
(Teste rulate: 84)
======================================