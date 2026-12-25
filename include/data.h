#ifndef DATA_H
#define DATA_H

typedef long long ll;

typedef enum {
    SEMEN,
    CAT,
    KERAMIK,
    SANITASI,
    ELEKTRONIK
} Category;

typedef struct {
    ll ID;
    Category CategoryID;
    char ItemName[100];
    char Description[200];
    ll Price;
} Item;

typedef struct {
    Item Items[1000];
    int ItemQty;
} Data;

#endif