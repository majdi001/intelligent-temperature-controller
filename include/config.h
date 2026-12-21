#ifndef CONFIG_H
#define CONFIG_H

typedef struct {
    float seuil_min;
    float seuil_max;
    int intervalle_mesure;
} Configuration;

int charger_config(const char *nom_fichier, Configuration *config);

int sauvegarder_config(const char *nom_fichier, Configuration config);

#endif