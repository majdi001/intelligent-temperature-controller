#include <stdio.h>
#include "config.h"

int charger_config(const char *nom_fichier, Configuration *config)
{
    FILE *fichier = fopen(nom_fichier, "r");

    if (fichier == NULL) {
        printf("Erreur : impossible d'ouvrir le fichier.\n");
        return 0;
    }

    int resultat = fscanf(fichier, "%f %f %d",
                          &config->seuil_min,
                          &config->seuil_max,
                          &config->intervalle_mesure);

    fclose(fichier);

    if (resultat != 3) {
        printf("Erreur : configuration invalide.\n");
        return 0;
    }

    if (config->seuil_min >= config->seuil_max ||
        config->intervalle_mesure <= 0) {
        printf("Erreur : valeurs de configuration incorrectes.\n");
        return 0;
    }

    return 1;
}

int sauvegarder_config(const char *nom_fichier, Configuration config)
{
    FILE *fichier = fopen(nom_fichier, "w");

    if (fichier == NULL) {
        printf("Erreur : impossible de sauvegarder la configuration.\n");
        return 0;
    }

    fprintf(fichier, "%.2f %.2f %d\n",
            config.seuil_min,
            config.seuil_max,
            config.intervalle_mesure);

    fclose(fichier);

    return 1;
}