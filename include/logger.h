#ifndef LOGGER_H
#define LOGGER_H

#include "decision.h"

int enregistrer_mesure(const char *nom_fichier,
                       float temperature,
                       TemperatureStatus statut);

#endif
