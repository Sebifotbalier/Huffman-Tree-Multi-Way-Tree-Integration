#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structura unui nod din arborele binar
typedef struct Nod
{
    int frecventa;                   // Frecventa nodului
    char *nume;                      // Numele (sir de caractere)
    struct Nod *stanga, *dreapta;    // Pointeri catre subarborii stang si drept
    struct NodMulti *radacina_multi; // Pointer catre radacina unui arbore multicai atasat (daca exista)
} Nod;

// Structura unui nod din arborele multicai
typedef struct NodMulti
{
    int frecventa;           // Frecventa nodului
    char nume[32];           // Numele nodului (sir cu lungime fixa)
    int nr_copii;            // Numarul de copii
    struct NodMulti **copii; // Vector de pointeri catre copiii nodului
} NodMulti;

// Structura pentru un heap minim
typedef struct
{
    Nod **vector;   // Vector de pointeri catre noduri
    int dimensiune; // Numarul curent de noduri
    int capacitate; // Capacitatea maxima alocata
} HeapMinim;

//========== CERINTA 1 - Construirea arborelui binar ==========

// Creeaza un nod nou in arborele binar
Nod *creaza_nod(int frecv, const char *nume, Nod *stanga, Nod *dreapta)
{
    Nod *nod_nou = malloc(sizeof(Nod));       // Aloca memorie pentru nod
    nod_nou->frecventa = frecv;               // Seteaza frecventa
    nod_nou->stanga = stanga;                 // Seteaza legatura la subarborele stang
    nod_nou->dreapta = dreapta;               // Seteaza legatura la subarborele drept
    nod_nou->radacina_multi = NULL;           // Initializeaza pointerul catre arborele multicai
    nod_nou->nume = malloc(strlen(nume) + 1); // Aloca memorie pentru nume
    strcpy(nod_nou->nume, nume);              // Copiaza numele
    return nod_nou;                           // Returneaza noul nod
}

// Compara doua noduri dupa frecventa, iar daca sunt egale, lexicografic
int compara_noduri(Nod *a, Nod *b)
{
    if (a->frecventa != b->frecventa)
        return a->frecventa - b->frecventa; // Diferenta frecventelor
    return strcmp(a->nume, b->nume);        // Comparare lexicografica
}

// Reorganizeaza heap-ul in sus (pentru mentinerea proprietatii de heap minim)
void reorganizeaza_sus(HeapMinim *heap, int index)
{
    while (index > 0)
    {
        int parinte = (index - 1) / 2; // Indexul parintelui
        if (compara_noduri(heap->vector[index], heap->vector[parinte]) < 0)
        {
            Nod *temp = heap->vector[index]; // Interschimbare daca fiul e mai mic
            heap->vector[index] = heap->vector[parinte];
            heap->vector[parinte] = temp;
            index = parinte; // Continua reorganizarea
        }
        else
        {
            break; // Proprietatea este satisfacuta
        }
    }
}

// Reorganizeaza heap-ul in jos (dupa extragerea minimului)
void reorganizeaza_jos(HeapMinim *heap, int index)
{
    int cel_mai_mic = index; // Presupune ca nodul curent este minim
    int copil_stanga = 2 * index + 1;
    int copil_dreapta = 2 * index + 2;

    // Verifica daca copilul stanga este mai mic
    if (copil_stanga < heap->dimensiune && compara_noduri(heap->vector[copil_stanga], heap->vector[cel_mai_mic]) < 0)
        cel_mai_mic = copil_stanga;

    // Verifica daca copilul dreapta este mai mic
    if (copil_dreapta < heap->dimensiune && compara_noduri(heap->vector[copil_dreapta], heap->vector[cel_mai_mic]) < 0)
        cel_mai_mic = copil_dreapta;

    if (cel_mai_mic != index)
    {
        Nod *temp = heap->vector[index];
        heap->vector[index] = heap->vector[cel_mai_mic];
        heap->vector[cel_mai_mic] = temp;
        reorganizeaza_jos(heap, cel_mai_mic); // Reorganizeaza recursiv
    }
}

// Insereaza un nod in heap
void insereaza_in_heap(HeapMinim *heap, Nod *nod)
{
    heap->vector[heap->dimensiune] = nod;      // Adauga la final
    reorganizeaza_sus(heap, heap->dimensiune); // Reorganizeaza pentru a mentine proprietatea
    heap->dimensiune++;                        // Creste dimensiunea
}

// Extrage nodul cu frecventa minima din heap
Nod *extrage_minimul(HeapMinim *heap)
{
    if (heap->dimensiune == 0)
        return NULL;                                      // Heap gol
    Nod *minim = heap->vector[0];                         // Minim este primul nod
    heap->vector[0] = heap->vector[heap->dimensiune - 1]; // Inlocuieste cu ultimul
    heap->dimensiune--;                                   // Redu dimensiunea
    reorganizeaza_jos(heap, 0);                           // Reorganizeaza heap-ul
    return minim;                                         // Returneaza nodul minim
}

// Construieste arborele binar din noduri frunza
Nod *construieste_arbore(FILE *fisier_intrare)
{
    int n;
    fscanf(fisier_intrare, "%d", &n); // Citeste numarul de noduri

    HeapMinim heap;
    heap.vector = malloc(sizeof(Nod *) * (n + 100)); // Aloca spatiu pentru heap
    heap.capacitate = n + 100;
    heap.dimensiune = 0;

    for (int i = 0; i < n; i++)
    { // Citeste fiecare nod frunza
        int frecv;
        char nume[32];
        fscanf(fisier_intrare, "%d %s", &frecv, nume);                 // Citeste frecventa si numele
        insereaza_in_heap(&heap, creaza_nod(frecv, nume, NULL, NULL)); // Creeaza si insereaza nodul in heap
    }

    while (heap.dimensiune > 1)
    {                                         // Cat timp mai sunt minim 2 noduri
        Nod *primul = extrage_minimul(&heap); // Extrage doua noduri cu frecventa minima
        Nod *al_doilea = extrage_minimul(&heap);

        Nod *stanga, *dreapta;
        if (primul->frecventa < al_doilea->frecventa || // Daca primul e mai mic
            (primul->frecventa == al_doilea->frecventa && strcmp(primul->nume, al_doilea->nume) < 0))
        {
            stanga = primul;
            dreapta = al_doilea;
        }
        else
        {
            stanga = al_doilea;
            dreapta = primul;
        }

        int frecv_noua = stanga->frecventa + dreapta->frecventa; // Calculeaza frecventa noului nod
        int lungime_nume = strlen(stanga->nume) + strlen(dreapta->nume) + 1;
        char *nume_nou = malloc(lungime_nume); // Creeaza numele noului nod
        snprintf(nume_nou, lungime_nume, "%s%s", stanga->nume, dreapta->nume);

        Nod *parinte = creaza_nod(frecv_noua, nume_nou, stanga, dreapta); // Creeaza nodul parinte
        free(nume_nou);                                                   // Elibereaza memoria temporara pt nume
        insereaza_in_heap(&heap, parinte);                                // Insereaza nodul parinte in heap
    }

    Nod *radacina = extrage_minimul(&heap); // Ultimul nod ramas este radacina
    free(heap.vector);                      // Elibereaza vectorul heapului
    return radacina;                        // Returneaza arborele construit
}

// Afiseaza arborele binar pe niveluri (BFS)
void afiseaza_pe_niveluri(Nod *radacina, FILE *fisier_iesire)
{
    if (!radacina)
        return; // Daca radacina este NULL, nu afiseaza nimic

    Nod *coada[1024];                   // Coada pentru BFS
    int inceput_nivel[1024];            // Retine cate noduri sunt pe fiecare nivel
    int fata = 0, spate = 0, nivel = 0; // Indici pentru coada si niveluri
    coada[spate++] = radacina;          // Adauga radacina in coada
    inceput_nivel[0] = 1;               // Nivelul 0 contine 1 nod

    while (fata < spate)
    {                                               // Cat timp mai sunt noduri de procesat
        int noduri_pe_nivel = inceput_nivel[nivel]; // Cate noduri avem la nivelul curent
        inceput_nivel[++nivel] = 0;                 // Initializam nivelul urmator cu 0

        for (int i = 0; i < noduri_pe_nivel; i++)
        {
            Nod *nod_curent = coada[fata++];                                          // Extragem urmatorul nod din coada
            fprintf(fisier_iesire, "%d-%s", nod_curent->frecventa, nod_curent->nume); // Afisam frecventa si numele
            if (i < noduri_pe_nivel - 1)
                fprintf(fisier_iesire, " "); // Adauga spatiu intre noduri pe acelasi nivel

            if (nod_curent->stanga)
            { // Adauga copilul stang in coada
                coada[spate++] = nod_curent->stanga;
                inceput_nivel[nivel]++; // Incrementeaza contorul pentru nivelul urmator
            }
            if (nod_curent->dreapta)
            { // Adauga copilul drept in coada
                coada[spate++] = nod_curent->dreapta;
                inceput_nivel[nivel]++;
            }
        }
        fprintf(fisier_iesire, "\n"); // Trecem la linia urmatoare pentru nivel nou
    }
}

//========== CERINTA 2 - Decodificare ==========

// Functie de decodificare a unui mesaj binar folosind arborele binar
void decodifica(FILE *fisier_intrare, FILE *fisier_iesire, Nod *radacina)
{
    int n;
    fscanf(fisier_intrare, "%d\n", &n); // Citeste numarul de linii de cod binar
    char buffer[1005];                  // Buffer pentru fiecare linie

    for (int i = 0; i < n; i++)
    {
        fgets(buffer, sizeof(buffer), fisier_intrare); // Citeste linia de cod binar

        size_t lungime = strlen(buffer); // Eliminam newline de la final
        if (lungime > 0 && buffer[lungime - 1] == '\n')
            buffer[lungime - 1] = '\0';

        Nod *curent = radacina; // Incepem de la radacina
        for (int j = 0; buffer[j] != '\0'; j++)
        {
            if (buffer[j] == '0')
                curent = curent->stanga; // Mergem la copilul stang pentru 0
            else if (buffer[j] == '1')
                curent = curent->dreapta; // Mergem la copilul drept pentru 1

            if (!curent->stanga && !curent->dreapta)
            {                                               // Daca e frunza
                fprintf(fisier_iesire, "%s", curent->nume); // Afisam numele nodului
                if (buffer[j + 1] != '\0')                  // Daca mai urmeaza un cod, adaugam spatiu
                    fprintf(fisier_iesire, " ");
                curent = radacina; // Revenim la radacina pentru urmatorul cod
            }
        }
        fprintf(fisier_iesire, "\n"); // Linia urmatoare dupa fiecare mesaj
    }
}

// Functie auxiliara care gaseste calea binara catre o frunza cu un anumit nume
int gaseste_calea(Nod *nod, const char *tinta, char *cale, int adancime)
{
    if (!nod)
        return 0; // Nod NULL, returnam fals

    if (strcmp(nod->nume, tinta) == 0)
    { // Daca am gasit tinta
        cale[adancime] = '\0';
        return 1;
    }

    cale[adancime] = '0';
    if (gaseste_calea(nod->stanga, tinta, cale, adancime + 1)) // Cauta in stanga
        return 1;

    cale[adancime] = '1';
    if (gaseste_calea(nod->dreapta, tinta, cale, adancime + 1)) // Cauta in dreapta
        return 1;

    return 0; // Nu a fost gasit
}

//========== CERINTA 3 - Codificare ==========

// Codifica o lista de frunze in baza cailor binare din arbore
void codifica(FILE *fisier_intrare, FILE *fisier_iesire, Nod *radacina)
{
    int n;
    fscanf(fisier_intrare, "%d\n", &n); // Citeste numarul de cuvinte

    for (int i = 0; i < n; i++)
    {
        char nume[32];
        fgets(nume, sizeof(nume), fisier_intrare); // Citeste un nume

        size_t lungime = strlen(nume);
        if (lungime > 0 && nume[lungime - 1] == '\n') // Eliminam newline
            nume[lungime - 1] = '\0';

        char cale[1024];
        gaseste_calea(radacina, nume, cale, 0); // Obtinem calea binara
        fprintf(fisier_iesire, "%s", cale);     // Afisam fara newline intre coduri
    }
    fprintf(fisier_iesire, "\n"); // La final adaugam un newline
}

// ========== CERINTA 4 - Transmiterea frunzelor din LCA ==========

// Colecteaza toate frunzele dintr-un subarbore si le salveaza intr-o lista
void colecteaza_frunze(Nod *nod, char frunze[][32], int *contor)
{
    if (!nod)
        return; // Nod NULL, nu facem nimic

    if (!nod->stanga && !nod->dreapta)
    {                                       // Daca este frunza
        strcpy(frunze[*contor], nod->nume); // Copiem numele in lista de frunze
        (*contor)++;                        // Incrementam contorul
    }

    colecteaza_frunze(nod->stanga, frunze, contor);  // Continuam in stanga
    colecteaza_frunze(nod->dreapta, frunze, contor); // Continuam in dreapta
}

// Verifica daca un nume exista intr-o lista de nume
int e_in_lista(char nume[32], char lista[][32], int n)
{
    for (int i = 0; i < n; i++)
        if (strcmp(nume, lista[i]) == 0)
            return 1; // Gasit
    return 0;         // Nu exista
}

// Cauta LCA-ul unui set de frunze, returneaza nodul comun cel mai jos
Nod *gaseste_lca_strict(Nod *nod, char lista[][32], int n, int *gasit_contor)
{
    if (!nod)
        return NULL; // Nod inexistent

    int contor_stanga = 0, contor_dreapta = 0;
    Nod *lca_stanga = gaseste_lca_strict(nod->stanga, lista, n, &contor_stanga);    // Cauta in stanga
    Nod *lca_dreapta = gaseste_lca_strict(nod->dreapta, lista, n, &contor_dreapta); // Cauta in dreapta

    // Dacă nod este frunză (adică nu are copii) și nod->nume se regăsește în lista de nume (lista), atunci contor_propriu devine 1, altfel devine 0
    int contor_propriu = (e_in_lista(nod->nume, lista, n) && !nod->stanga && !nod->dreapta) ? 1 : 0;
    *gasit_contor = contor_stanga + contor_dreapta + contor_propriu;

    if (lca_stanga && lca_dreapta)
        return nod; // Daca am gasit in ambele ramuri, acesta e LCA
    if (lca_stanga)
        return lca_stanga; // Gasit doar in stanga
    if (lca_dreapta)
        return lca_dreapta; // Gasit doar in dreapta
    if (*gasit_contor == n)
        return nod; // Toti gasiti sub acest nod

    return NULL; // Niciun LCA gasit
}

// Functie publica pentru gasirea LCA-ului unui set de frunze
Nod *gaseste_lca(Nod *radacina, char lista[][32], int n)
{
    int dummy = 0;
    return gaseste_lca_strict(radacina, lista, n, &dummy); // Apeleaza functia recursiva auxiliara
}

// Parcurge DFS si afiseaza frunzele dintr-un subarbore dat
void dfs_toate_frunzele(Nod *nod, FILE *fisier_iesire, int *primul)
{
    if (!nod)
        return;

    if (!nod->stanga && !nod->dreapta)
    { // Daca este frunza
        if (!*primul)
            fprintf(fisier_iesire, " ");         // Spatiu intre frunze
        fprintf(fisier_iesire, "%s", nod->nume); // Afiseaza numele frunzei
        *primul = 0;
        return;
    }

    dfs_toate_frunzele(nod->stanga, fisier_iesire, primul);  // Parcurge stanga
    dfs_toate_frunzele(nod->dreapta, fisier_iesire, primul); // Parcurge dreapta
}

// Functia principala pentru cerinta 4: afiseaza toate frunzele din subarborele LCA
void transmite(FILE *fisier_intrare, FILE *fisier_iesire, Nod *radacina)
{
    int n;
    fscanf(fisier_intrare, "%d", &n); // Citeste numarul de sateliti
    char lista_sateliti[100][32];
    for (int i = 0; i < n; i++)
    {
        fscanf(fisier_intrare, "%s", lista_sateliti[i]); // Citeste fiecare nume de satelit
    }

    Nod *lca = gaseste_lca(radacina, lista_sateliti, n); // Gaseste LCA-ul comun
    int primul = 1;
    if (lca)
        dfs_toate_frunzele(lca, fisier_iesire, &primul); // Afiseaza toate frunzele din subarbore

    fprintf(fisier_iesire, "\n"); // Newline final
}

// ========== CERINTA 5 - Multi-arbori si distanta intre noduri ==========

// Creeaza un nod nou in arborele multicai
NodMulti *creaza_nod_multi(int frecv, const char *nume)
{
    NodMulti *nod = malloc(sizeof(NodMulti)); // Aloca memorie pentru nod
    nod->frecventa = frecv;                   // Seteaza frecventa
    strcpy(nod->nume, nume);                  // Copiaza numele
    nod->nr_copii = 0;                        // Initial nu are copii
    nod->copii = NULL;                        // Vectorul de copii este NULL
    return nod;                               // Returneaza nodul creat
}

// Cauta un nod in arborele binar dupa nume
Nod *gaseste_nod_dupa_nume(Nod *radacina, const char *nume)
{
    if (!radacina)
        return NULL;
    if (!strcmp(radacina->nume, nume)) // Daca am gasit nodul cautat
        return radacina;

    Nod *stanga = gaseste_nod_dupa_nume(radacina->stanga, nume); // Cauta in subarborele stang
    if (stanga)
        return stanga;

    Nod *dreapta = gaseste_nod_dupa_nume(radacina->dreapta, nume); // Cauta in subarborele drept
    return dreapta;
}

// Cauta un nod intr-un arbore multicai dupa nume
NodMulti *gaseste_nod_multi_dupa_nume(NodMulti *radacina, const char *nume)
{
    if (!radacina)
        return NULL;
    if (strcmp(radacina->nume, nume) == 0) // Daca am gasit nodul cautat
        return radacina;

    if (radacina->copii) // Daca nodul are copii, cauta in fiecare copil
    {
        for (int i = 0; i < radacina->nr_copii; i++)
        {
            NodMulti *rezultat = gaseste_nod_multi_dupa_nume(radacina->copii[i], nume); // Cauta in copilul i
            if (rezultat)
                return rezultat;
        }
    }
    return NULL;
}

// Construieste si ataseaza arbori multicai la nodurile din arborele principal
void ataseaza_multi_arbori(FILE *fisier_intrare, Nod *radacina)
{
    int nr_arbori;
    fscanf(fisier_intrare, "%d", &nr_arbori); // Citeste numarul de arbori multicai

    for (int i = 0; i < nr_arbori; i++)
    {
        char nume_atasare[32];
        int frecv_radacina;
        char nume_radacina[32];
        fscanf(fisier_intrare, "%s %d %s", nume_atasare, &frecv_radacina, nume_radacina); // Numele nodului din arborele principal + radacina arbore multicai

        Nod *tinta = gaseste_nod_dupa_nume(radacina, nume_atasare); // Gaseste nodul tinta in arborele principal
        if (!tinta)
            continue;

        NodMulti *radacina_multi = creaza_nod_multi(frecv_radacina, nume_radacina); // Creeaza arborele multicai
        tinta->radacina_multi = radacina_multi;                                     // Ataseaza arborele multicai

        int nr_parinti;
        fscanf(fisier_intrare, "%d", &nr_parinti); // Citeste cate noduri parinte are acest arbore

        for (int j = 0; j < nr_parinti; j++)
        {
            char nume_parinte[32];
            int nr_copii;
            fscanf(fisier_intrare, "%s %d", nume_parinte, &nr_copii); // Numele parintelui si numarul de copii

            NodMulti *parinte = gaseste_nod_multi_dupa_nume(radacina_multi, nume_parinte); // Cauta parintele
            if (!parinte)
                continue;

            parinte->nr_copii = nr_copii;
            parinte->copii = malloc(sizeof(NodMulti *) * nr_copii); // Aloca vectorul de copii

            for (int k = 0; k < nr_copii; k++)
            {
                int frecv_copil;
                char nume_copil[32];
                fscanf(fisier_intrare, "%d %s", &frecv_copil, nume_copil);     // Citeste fiecare copil
                parinte->copii[k] = creaza_nod_multi(frecv_copil, nume_copil); // Creeaza copilul si il adauga
            }
        }
    }
}

// Gaseste adancimea unui nod in arborele binar si salveaza adresa lui
int gaseste_adancime_in_arbore(Nod *radacina, const char *tinta, int adancime, Nod **gasit)
{
    if (gasit)
        *gasit = NULL;

    if (!radacina)
        return -1; // Nod NULL
    if (strcmp(radacina->nume, tinta) == 0)
    {
        if (gasit)
            *gasit = radacina; // Gasit, salveaza pointerul
        return adancime;       // Returneaza adancimea
    }

    int a1 = gaseste_adancime_in_arbore(radacina->stanga, tinta, adancime + 1, gasit);
    if (a1 != -1)
        return a1;

    int a2 = gaseste_adancime_in_arbore(radacina->dreapta, tinta, adancime + 1, gasit);
    return a2;
}

// Gaseste adancimea unui nod in arborele multicai si salveaza adresa lui
int gaseste_adancime_in_multi(NodMulti *radacina, const char *tinta, int adancime, NodMulti **gasit)
{
    if (gasit)
        *gasit = NULL; // Initializeaza gasit ca NULL

    if (!radacina) // Daca radacina este NULL, returneaza -1
        return -1;
    if (strcmp(radacina->nume, tinta) == 0) // Daca am gasit nodul cautat
    {
        *gasit = radacina; // Salveaza adresa nodului gasit
        return adancime;
    }

    if (radacina->copii) // Daca nodul are copii, cauta in fiecare copil
    {
        for (int i = 0; i < radacina->nr_copii; i++) // Itereaza prin copii
        {
            int a = gaseste_adancime_in_multi(radacina->copii[i], tinta, adancime + 1, gasit);
            if (a != -1)
                return a;
        }
    }
    return -1;
}

// Cauta un nod intr-unul din toti arborii multicai atasati si returneaza adresa si parintele
int gaseste_in_toti_multi(Nod *nod, const char *tinta, NodMulti **gasit, Nod **parinte_nod, int *adancime)
{
    if (!nod)
        return 0;

    if (nod->radacina_multi) // Daca nodul are un arbore multicai atasat
    {
        NodMulti *gasit_local = NULL;                                                                 // Nodul gasit in arborele multicai
        int adancime_locala = gaseste_adancime_in_multi(nod->radacina_multi, tinta, 0, &gasit_local); // Cauta in arborele multicai atasat
        if (adancime_locala != -1)                                                                    //
        {
            if (gasit)
                *gasit = gasit_local; // Salveaza nodul gasit
            if (parinte_nod)
                *parinte_nod = nod; // Salveaza parintele nodului in arborele principal
            if (adancime)
                *adancime = adancime_locala; // Salveaza adancimea nodului in arborele multicai
            return 1;
        }
    }
    // Cauta in subarborii stang si drept ai arborelui principal
    if (gaseste_in_toti_multi(nod->stanga, tinta, gasit, parinte_nod, adancime))
        return 1;
    if (gaseste_in_toti_multi(nod->dreapta, tinta, gasit, parinte_nod, adancime))
        return 1;

    return 0;
}

// Calculeaza distanta intre doua noduri, fie in arborele principal, fie in arborii multicai
int distanta_intre(Nod *radacina, const char *a, const char *b)
{
    if (!radacina || !a || !b) // Verificam daca radacina sau numele sunt NULL
        return -1;

    Nod *na = NULL, *nb = NULL;                               // Nodurile gasite in arborele principal
    int da = gaseste_adancime_in_arbore(radacina, a, 0, &na); // Adancimea lui a
    int db = gaseste_adancime_in_arbore(radacina, b, 0, &nb); // Adancimea lui b

    if (da != -1 && db != -1) // Daca ambele noduri sunt in arborele principal
    {
        if (na == nb) // Daca sunt acelasi nod
            return 0;
        char lista_temp[2][32];                          // Lista temporara pentru gasirea LCA
        strcpy(lista_temp[0], a);                        // Copiem numele lui a
        strcpy(lista_temp[1], b);                        // Copiem numele lui b
        Nod *lca = gaseste_lca(radacina, lista_temp, 2); // Gasim LCA-ul
        if (!lca)
            return -1;
        int dl = gaseste_adancime_in_arbore(radacina, lca->nume, 0, NULL); // Adancimea LCA-ului
        return da + db - 2 * dl;                                           // Distanta intre a si b
    }

    NodMulti *ma = NULL, *mb = NULL; // Nodurile gasite in arborii multicai
    Nod *pa = NULL, *pb = NULL;      // Parintele nodurilor gasite in arborii multicai
    int dma = -1, dmb = -1;          // Adancimile in arborii multicai

    if (da == -1 && !gaseste_in_toti_multi(radacina, a, &ma, &pa, &dma)) // Cauta in arborii multicai
        return -1;
    if (db == -1 && !gaseste_in_toti_multi(radacina, b, &mb, &pb, &dmb))
        return -1;

    if (da != -1 && mb) // Daca a este in arborele principal si b in arborele multicai
    {
        if (!pb) // Daca b nu a fost gasit in arborele multicai
            return -1;
        char lista_temp[2][32];
        strcpy(lista_temp[0], a);        // Copiem numele lui a
        strcpy(lista_temp[1], pb->nume); // Copiem numele lui b
        Nod *lca = gaseste_lca(radacina, lista_temp, 2);
        if (!lca) // Daca nu am gasit LCA
            return -1;
        int dpb = gaseste_adancime_in_arbore(radacina, pb->nume, 0, NULL); // Adancimea lui b in arborele principal
        int dl = gaseste_adancime_in_arbore(radacina, lca->nume, 0, NULL); // Adancimea LCA-ului
        return (da - dl) + (dpb - dl) + dmb + 1;                           // Distanta intre a si b
    }

    if (db != -1 && ma) // Daca b este in arborele principal si a in arborele multicai
    {
        if (!pa) // Daca a nu a fost gasit in arborele multicai
            return -1;
        char lista_temp[2][32];
        strcpy(lista_temp[0], b);                        // Copiem numele lui b
        strcpy(lista_temp[1], pa->nume);                 // Copiem numele lui a
        Nod *lca = gaseste_lca(radacina, lista_temp, 2); // Gasim LCA-ul
        if (!lca)                                        // Daca nu am gasit LCA
            return -1;
        int dpa = gaseste_adancime_in_arbore(radacina, pa->nume, 0, NULL); // Adancimea lui a in arborele principal
        int dl = gaseste_adancime_in_arbore(radacina, lca->nume, 0, NULL); // Adancimea LCA-ului
        return (db - dl) + (dpa - dl) + dma + 1;
    }

    if (ma && mb) // Daca ambele noduri sunt in arborii multicai
    {
        if (!pa || !pb) // Daca nu am gasit parintele pentru unul dintre noduri
            return -1;
        if (pa == pb) // Daca sunt acelasi nod in arborii multicai
            return dma + dmb;

        char lista_temp[2][32];
        strcpy(lista_temp[0], pa->nume); // Copiem numele lui a
        strcpy(lista_temp[1], pb->nume); // Copiem numele lui b
        Nod *lca = gaseste_lca(radacina, lista_temp, 2);
        if (!lca) // Daca nu am gasit LCA
            return -1;
        int dpa = gaseste_adancime_in_arbore(radacina, pa->nume, 0, NULL); // Adancimea lui a in arborele principal
        int dpb = gaseste_adancime_in_arbore(radacina, pb->nume, 0, NULL); // Adancimea lui b in arborele principal
        int dl = gaseste_adancime_in_arbore(radacina, lca->nume, 0, NULL); // Adancimea LCA-ului
        return dma + (dpa - dl) + (dpb - dl) + dmb + 2;                    // Distanta intre a si b in arborii multicai
    }

    return -1;
}

// Elibereaza memoria alocata pentru arborele binar
void elibereaza_arbore(Nod *nod)
{
    if (!nod)
        return;                      // Daca nodul este NULL, iesim
    elibereaza_arbore(nod->stanga);  // Elibereaza subarborele stang
    elibereaza_arbore(nod->dreapta); // Elibereaza subarborele drept
    free(nod->nume);                 // Elibereaza stringul nume
    free(nod);                       // Elibereaza nodul in sine
}

// Elibereaza memoria alocata pentru arborele multicai
void elibereaza_multi_arbore(NodMulti *nod)
{
    if (!nod)
        return;
    if (nod->copii)
    { // Daca are copii
        for (int i = 0; i < nod->nr_copii; i++)
            elibereaza_multi_arbore(nod->copii[i]); // Elibereaza recursiv fiecare copil
        free(nod->copii);                           // Elibereaza vectorul de copii
    }
    free(nod); // Elibereaza nodul
}

// Elibereaza toti arborii multicai atasati arborelui principal
void elibereaza_toti_multi(Nod *nod)
{
    if (!nod)
        return;
    if (nod->radacina_multi != NULL)
        elibereaza_multi_arbore(nod->radacina_multi); // Elibereaza arborele multicai atasat
    elibereaza_toti_multi(nod->stanga);               // Recursiv in stanga
    elibereaza_toti_multi(nod->dreapta);              // Recursiv in dreapta
}

// ==================== FUNCTIA PRINCIPALA ====================
int main(int argc, char *argv[])
{
    if (argc != 4)
    {
        fprintf(stderr, "Utilizare: %s -c1|-c2|-c3|-c4|-c5 fisier_intrare fisier_iesire\n", argv[0]);
        return 1; // Verifica numarul de argumente
    }

    FILE *fin = fopen(argv[2], "r");  // Deschide fisierul de intrare
    FILE *fout = fopen(argv[3], "w"); // Deschide fisierul de iesire

    if (!fin || !fout)
    {
        fprintf(stderr, "Eroare la deschiderea fisierelor.\n");
        return 1; // Verifica daca fisierele s-au deschis corect
    }

    Nod *radacina = NULL; // Declaram radacina arborelui principal

    if (strcmp(argv[1], "-c1") == 0)
    {
        radacina = construieste_arbore(fin);  // Construieste arborele
        afiseaza_pe_niveluri(radacina, fout); // Afiseaza arborele pe niveluri
        elibereaza_arbore(radacina);          // Elibereaza memoria
    }
    else if (strcmp(argv[1], "-c2") == 0)
    {
        radacina = construieste_arbore(fin); // Construieste arborele

        rewind(fin); // Repornim citirea fisierului
        int dummy_n;
        fscanf(fin, "%d", &dummy_n);
        for (int i = 0; i < dummy_n; i++)
        {
            int dummy_frecv;
            char dummy_nume[32];
            fscanf(fin, "%d %s", &dummy_frecv, dummy_nume);
        }

        decodifica(fin, fout, radacina); // Aplica decodificarea
        elibereaza_arbore(radacina);
    }
    else if (strcmp(argv[1], "-c3") == 0)
    {
        radacina = construieste_arbore(fin);

        rewind(fin);
        int dummy_n;
        fscanf(fin, "%d", &dummy_n);
        for (int i = 0; i < dummy_n; i++)
        {
            int dummy_frecv;
            char dummy_nume[32];
            fscanf(fin, "%d %s", &dummy_frecv, dummy_nume);
        }

        codifica(fin, fout, radacina);
        elibereaza_arbore(radacina);
    }
    else if (strcmp(argv[1], "-c4") == 0)
    {
        radacina = construieste_arbore(fin);

        rewind(fin);
        int dummy_n;
        fscanf(fin, "%d", &dummy_n);
        for (int i = 0; i < dummy_n; i++)
        {
            int dummy_frecv;
            char dummy_nume[32];
            fscanf(fin, "%d %s", &dummy_frecv, dummy_nume);
        }

        transmite(fin, fout, radacina); // Transmite frunzele din LCA
        elibereaza_arbore(radacina);
    }
    else if (strcmp(argv[1], "-c5") == 0)
    {
        radacina = construieste_arbore(fin);

        rewind(fin);
        int dummy_n;
        fscanf(fin, "%d", &dummy_n);
        for (int i = 0; i < dummy_n; i++)
        {
            int dummy_frecv;
            char dummy_nume[32];
            fscanf(fin, "%d %s", &dummy_frecv, dummy_nume);
        }

        ataseaza_multi_arbori(fin, radacina); // Creeaza si ataseaza arborii multicai

        char nod1[32], nod2[32];
        fscanf(fin, "%s %s", nod1, nod2); // Citeste cele doua noduri pentru calculul distantei
        int dist = distanta_intre(radacina, nod1, nod2);
        fprintf(fout, "%d\n", dist); // Afiseaza distanta

        elibereaza_toti_multi(radacina); // Elibereaza arborii multicai
        elibereaza_arbore(radacina);     // Elibereaza arborele principal
    }

    fclose(fin);  // Inchide fisierul de intrare
    fclose(fout); // Inchide fisierul de iesire
    return 0;     // Programul s-a terminat cu succes
}
