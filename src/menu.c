#include <stdio.h>
#include <stdlib.h>
#include <conio.h>

#include "../include/menu.h"

void DisplayMenu(int selected) {
    const char *Menu[] = {
        "(T) Tambah Data",
        "(U) Ubah Data",
        "(H) Hapus Data",
        "(L) Tampilkan Data",
        "(K) Keluar"
    };

    system("cls");

    printf("[===== APLIKASI INVENTARIS TOKO SIX SEVEN =====]\n\n");

    for (int i = 0; i < 5; i++) {
        if (i == selected) printf(" > %s\n", Menu[i]);
        else printf("   %s\n", Menu[i]);
    }

    printf("\nGunakan tombol arrow atas dan bawah atau shortcut T/U/H/L/K.\n");
}

void DisplayItem(int selected, const char *title, const char *quitText) {
    const char *Items[] = {
        "(S) Semen",
        "(C) Cat",
        "(K) Keramik",
        "(A) Sanitasi",
        "(E) Elektronik",
        quitText
    };

    system("cls");

    printf("[===== %s =====]\n\n", title);

    for (int i = 0; i < 6; i++) {
        if (i == selected) {
            printf(" > ");
            printf("%s\n", Items[i]);
        } else {
            printf("   %s\n", Items[i]);
        }
    }

    printf("\nGunakan tombol arrow atas dan bawah lalu enter, atau tekan huruf dalam kurung.\n");
}

int ShowMenu(void) {
    int selected = 0;
    int key;

    while (1) {
        DisplayMenu(selected);

        key = _getch();

        if (key == 0 || key == 224) {
            key = _getch();

            if (key == 72) selected = (selected -1 + 5) % 5;
            else if (key == 80) selected = (selected + 1) % 5;
        } else {
            switch (key) {
                case 't':
                case 'T':
                    return 0;

                case 'u':
                case 'U':
                    return 1;

                case 'h':
                case 'H':
                    return 2;

                case 'l':
                case 'L':
                    return 3;

                case 'k':
                case 'K':
                    return 4;

                case 13:
                    return selected;
            }
        }
    }
}

int ShowItem(const char *title, const char *quitText) {
    int selected = 0;
    int key;

    while (1) {
        DisplayItem(selected, title, quitText);
        key = _getch();

        if (key == 0 || key == 224) {
            key = _getch();

            if (key == 72) selected = (selected -1 + 6) % 6;
            else if (key == 80) selected = (selected + 1) % 6;
        } else {
            switch (key) {
                case 's':
                case 'S':
                    return 0;

                case 'c':
                case 'C':
                    return 1;

                case 'k':
                case 'K':
                    return 2;

                case 'a':
                case 'A':
                    return 3;

                case 'e':
                case 'E':
                    return 4;

                case 'q':
                case 'Q':
                    return 5;

                case 13:
                    return selected;
            }
        }
    }
}