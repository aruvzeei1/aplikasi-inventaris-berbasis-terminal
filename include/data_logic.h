#ifndef DATA_LOGIC
#define DATA_LOGIC

#include "data.h"

int AddItem(Data *data, Item item);

int FindItem(const Data *data, ll id);

int UpdateItem(Data *data, ll id, const Item *newItem);

int DeleteItem(Data *data, ll id);

#endif