#include <stdio.h>
#include <string.h>
#include "config.h"
#include "card.h"
#include "building.h"

int loadStats(const char *path)
{
    FILE *file = fopen(path, "r");
    if (file == NULL)
    {
        return 0;
    }

    char line[128];
    int i = 0;

    while (i < CARD_COUNT && fgets(line, sizeof(line), file) != NULL)
    {
        if (line[0] == '#' || line[0] == '\n' || line[0] == '\r')
        {
            continue;
        }

        char name[CARD_NAME_LEN];
        float hp;
        float damage;
        float delay;
        int cost;

        if (sscanf(line, "%15s %f %f %f %d", name, &hp, &damage, &delay, &cost) == 5)
        {
            strcpy(cardNames[i], name);
            unitHp[i] = hp;
            unitDamage[i] = damage;
            buildingDelay[i] = delay;
            cardCost[i] = cost;
            i = i + 1;
        }
    }

    fclose(file);
    return 1;
}
