#include <string.h>
#include <stdlib.h>
#include "../include/data_logic.h"

int FindItem(const Data *data, ll id) {
    for (int i = 0; i < data->ItemQty; i++) {
        if (data->Items[i].ID == id) {
            return i;
        }
    }

    return -1;
}

int AddItem(Data *data, Item item) {
    if (data->ItemQty >= 1000) {
        return 507;
    }

    if (FindItem(data, item.ID) != -1) {
        return 409;
    }

    data->Items[data->ItemQty++] = item;
    return 201;
}

int UpdateItem(Data *data, ll id, const Item *newItem) {
    ll index = FindItem(data, id);

    if (index == -1) {
        return 404;
    }

    strcpy(data->Items[index].Description, newItem->Description);
    data->Items[index].CategoryID = newItem->CategoryID;
    strcpy(data->Items[index].ItemName, newItem->ItemName);
    data->Items[index].Price = newItem->Price;

    return 200;
}

int DeleteItem(Data *data, ll id) {
    ll index = FindItem(data, id);

    if (index == -1) {
        return 404;
    }

    for (int i = (int)index; i < data->ItemQty - 1; i++) {
        data->Items[i] = data->Items[i + 1];
    }
    data->ItemQty--;

    return 200;
}