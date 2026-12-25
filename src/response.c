#include <stdio.h>
#include "../include/response.h"

void HandleResponse(int status) {
    switch (status) {
        case 200:
            printf("Success!\n");
            break;
        case 201:
            printf("Created!\n");
            break;
        case 400:
            printf("Bad request!\n");
            break;
        case 404:
            printf("Not found!\n");
            break;
        case 409:
            printf("Duplicate ID!\n");
            break;
        case 500:
            printf("Internal error!\n");
            break;
        case 507:
            printf("Inventory full!\n");
            break;
        default:
            printf("Unknown status!\n");
    }
}