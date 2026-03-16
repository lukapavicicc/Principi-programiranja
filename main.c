#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/* Generiše slučajan broj u opsegu [1, 100] */
int generisi_slucajan_broj(void) {
    /* Inicijalizacija generatora slučajnih brojeva samo jednom */
    static int inicijalizovan = 0;
    if (!inicijalizovan) {
        srand((unsigned int)time(NULL));
        inicijalizovan = 1;
    }

    return (rand() % 100) + 1;
}

/* 
 * Upoređuje unos korisnika sa tajnim brojem.
 * Vraća:
 *  -1 ako je unos manji od tajnog broja
 *   0 ako je jednak
 *   1 ako je veći
 */
int uporedi_brojeve(int tajni, int pokusaj) {
    if (pokusaj < tajni) {
        return -1;
    } else if (pokusaj > tajni) {
        return 1;
    } else {
        return 0;
    }
}

/* Ispisuje odgovarajuću poruku na osnovu rezultata poređenja */
void ispisi_poruku(int rezultat) {
    if (rezultat < 0) {
        printf("Tajni broj je VEĆI od vašeg unosa.\n");
    } else if (rezultat > 0) {
        printf("Tajni broj je MANJI od vašeg unosa.\n");
    } else {
        printf("Čestitamo, pogodili ste broj!\n");
    }
}

int main(void) {
    int tajni_broj = generisi_slucajan_broj();
    int pokusaj = 0;
    int broj_pokusaja = 0;
    int rezultat = 0;

    printf("=====================================\n");
    printf("       Igra pogađanja broja\n");
    printf("  (pogodite broj između 1 i 100)\n");
    printf("=====================================\n\n");

    do {
        printf("Unesite cijeli broj između 1 i 100: ");
        if (scanf("%d", &pokusaj) != 1) {
            /* Ako unos nije cijeli broj, očisti ulaz i nastavi */
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {
                /* samo čistimo bafer */
            }
            printf("Neispravan unos. Molimo unesite cijeli broj.\n\n");
            continue;
        }

        if (pokusaj < 1 || pokusaj > 100) {
            printf("Broj mora biti u opsegu od 1 do 100.\n\n");
            continue;
        }

        broj_pokusaja++;
        rezultat = uporedi_brojeve(tajni_broj, pokusaj);
        ispisi_poruku(rezultat);

        if (rezultat != 0) {
            printf("Broj pokušaja do sada: %d\n\n", broj_pokusaja);
        }

    } while (rezultat != 0);

    printf("Ukupan broj pokušaja: %d\n", broj_pokusaja);
    printf("Kraj programa.\n");

    return 0;
}

