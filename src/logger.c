#include <stdio.h>
#include <time.h>
#include "logger.h"

int enregistrer_mesure(const char *nom_fichier,
                       float temperature,
                       TemperatureStatus statut)
{
    FILE *fichier = fopen(nom_fichier, "a");

    if (fichier == NULL) {
        printf("Erreur : impossible d'ouvrir le fichier de journalisation.\n");
        return 0;
    }

    time_t maintenant = time(NULL);
    struct tm *date_actuelle = localtime(&maintenant);

    if (date_actuelle == NULL) {
        fclose(fichier);
        return 0;
    }

    char *etat;

    switch (statut) {
        case TEMP_LOW:
            etat = "TOO LOW";
            break;

        case TEMP_NORMAL:
            etat = "NORMAL";
            break;

        case TEMP_HIGH:
            etat = "TOO HIGH";
            break;

        default:
            etat = "UNKNOWN";
            break;
    }

    fprintf(fichier,
            "%02d/%02d/%04d %02d:%02d:%02d | Temperature: %.2f C | Status: %s\n",
            date_actuelle->tm_mday,
            date_actuelle->tm_mon + 1,
            date_actuelle->tm_year + 1900,
            date_actuelle->tm_hour,
            date_actuelle->tm_min,
            date_actuelle->tm_sec,
            temperature,
            etat);

    fclose(fichier);

    return 1;
}
