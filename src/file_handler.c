#include <stdio.h>
#include "../include/file_handler.h"

int LoadData(Data *data, const char *filename) {
    FILE *file = fopen(filename, "r");

    if (file == NULL) {
        data->ItemQty = 0;
        return 500;
    }

    data->ItemQty = 0;

    char line[512];

    while (fgets(line, sizeof(line), file) != NULL) {
        if (data->ItemQty >= 1000) {
            fclose(file);
            return 507;
        }

        if (line[0] == '\n' || line[0] == '\r') continue;

        Item item;
        int kategori;

        int result = sscanf(
            line,
            "%lld|%d|%99[^|]|%199[^|]|%lld",
            &item.ID,
            &kategori,
            item.ItemName,
            item.Description,
            &item.Price
        );

        if (result != 5) {
            fclose(file);
            data->ItemQty = 0;
            return 400;
        }

        if (kategori < SEMEN || kategori > ELEKTRONIK) {
            fclose(file);
            data->ItemQty = 0;
            return 400;
        }

        item.CategoryID = (Category)kategori;
        data->Items[data->ItemQty] = item;
        data->ItemQty++;
    }

    fclose(file);
    return 200;
}

int WriteData(const Data *data, const char *filename) {
    FILE *file = fopen(filename, "w");

    if (file == NULL) {
        return 500;
    }

    for (int i = 0; i < data->ItemQty; i++) {
        Item item = data->Items[i];

        fprintf(
            file,
            "%lld|%d|%s|%s|%lld\n",
            item.ID,
            item.CategoryID,
            item.ItemName,
            item.Description,
            item.Price
        );
    }

    fclose(file);
    return 200;

}