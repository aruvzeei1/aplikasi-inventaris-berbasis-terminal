#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <conio.h>

#include "include/data.h"
#include "include/file_handler.h"
#include "include/data_logic.h"
#include "include/response.h"
#include "include/menu.h"

#define FILE_DATA "data/data.txt"

const char *Items[] = {"Semen", "Cat", "Keramik", "Sanitasi", "Elektronik"};

void Show(const Data *data) {
    printf("\n\n[===== DAFTAR ITEM =====]\n");
    for (int i = SEMEN; i <= ELEKTRONIK; i++) {
        printf("\n[=== %s ===]\n", Items[i]);
        int qty = 0;

        for (int j = 0; j < data->ItemQty; j++) {
            if ((int)data->Items[j].CategoryID != i) continue;

            printf(
                "> [%lld] %s\n\t=> Rp%lld\n\t=> %s\n\n",
                data->Items[j].ID,
                data->Items[j].ItemName,
                data->Items[j].Price,
                data->Items[j].Description
            );
            qty++;
        }

        if (!qty) {
            printf("\n> Belum ada data\n");
        }
    }
}

void ReadLine(char *buffer, int size) {
    fgets(buffer, size, stdin);
    buffer[strcspn(buffer, "\n")] = '\0';
}

void Add(Data *data) {
    Item item = {0};
    char line[256];

    if (data->ItemQty >= 1000) {
        printf("\n\n[INFO] Gudang sudah penuh!!!");
        return;
    }

    for (int i = 0; i < data->ItemQty; i++) {
        if (data->Items[i].ID > item.ID) {
            item.ID = data->Items[i].ID;
        }
    }
    item.ID++;

    int choice = ShowItem("Pilih Kategori Item", "(Q)Batal");
    if (choice == 5) {
        return;
    }

    item.CategoryID = (Category)choice;

    system("cls");
    printf("[===== TAMBAH DATA =====]\n");
    printf("Kelompok: %s\n", Items[item.CategoryID]);
    printf("\n[INFO] JANGAN PERNAH MEMASUKKAN KARAKTER '|' KE DALAM ENTRY\n");

    while (1) {
        printf("\n[ENTRY] Masukkan Nama Item:\n > ");
        ReadLine(line, sizeof(line));

        if (line[0] == '\0') {
            printf("[ERROR] Nama tidak boleh kosong!\n");
            continue;
        }

        if (strlen(line) >= sizeof(item.ItemName) || strchr(line, '|') != NULL) {
            printf("[ERROR] Nama terlalu panjang atau terdapat karakter '|'. Coba lagi.\n");
            continue;
        }

        strcpy(item.ItemName, line);
        break;
    }

    while (1) {
        printf("\n[ENTRY] Masukkan Harga untuk %s:\n > ", item.ItemName);
        ReadLine(line, sizeof(line));

        if (line[0] == '\0' || strlen(line) > 15 || strspn(line, "0123456789") != strlen(line)) {
            printf("[ERROR] Harap masukkan HANYA ANGKA (maks. 15 digit)!\n");
            continue;
        }

        item.Price = atoll(line);
        break;
    }

    while (1) {
        printf("\n[ENTRY] Masukkan Keterangan Singkat (maks. 199 karakter):\n > ");
        ReadLine(line, sizeof(line));

        if (line[0] == '\0') {
            printf("[ERROR] Keterangan tidak boleh kosong!\n");
            continue;
        }

        if (strlen(line) >= sizeof(item.Description) || strchr(line, '|') != NULL) {
            printf("[ERROR] Keterangan terlalu panjang atau terdapat karakter '|'. Coba lagi.\n");
            continue;
        }

        strcpy(item.Description, line);
        break;
    }

    int res = AddItem(data, item);
    if (res != 201) {
        HandleResponse(res);
        return;
    }

    int res2 = WriteData(data, FILE_DATA);
    if (res2 != 200) {
        HandleResponse(res2);
        return;
    }

    printf("\n[INFO] Berhasil menambahkan item %s ke database!\nSlot gudang tersisa: %d\n", item.ItemName, 1000 - data->ItemQty);
}

void Update(Data *data) {
    Show(data);

    char line[256];

    ll id;
    int index;

    printf("\n\n[===== UBAH DATA =====]");

    while (1) {
        printf("\n\n[ENTRY] Masukkan ID item yang akan diubah (kosongkan untuk membatalkan):\n > ");
        ReadLine(line, sizeof(line));

        if (line[0] == '\0') {
            printf("\n\n[INFO] Berhasil membatalkan perubahan.");
            return;
        }

        id = atoll(line);
        index = FindItem(data, id);
        if (index == -1) {
            printf("\n\n[ERROR] Item dengan ID %lld tidak ditemukan! Coba masukkan ID lain!\n", id);
            continue;
        } else break;
    }

    Item prevItem = data->Items[index];
    Item newItem = prevItem;

    int choice = ShowItem("Edit Kategori", "(Q) Skip deh, gamau edit ini");
    if (choice != 5) {
        newItem.CategoryID = (Category)choice;
    }
    system("cls");

    printf("\n\n[===== UBAH DATA =====]");

    while (1) {
        printf("\n\n[INFO] JANGAN PERNAH MEMASUKKAN KARAKTER '|' KE DALAM ENTRY");
        printf("\n\n[ENTRY] Ubah Nama item (kosongkan jika tidak mengubah)\nNama lama: %s\nNama baru: ", newItem.ItemName);
        ReadLine(line, sizeof(line));

        if (line[0] == '\0') {
            strcpy(newItem.ItemName, prevItem.ItemName);
            break;
        }

        if (strlen(line) >= sizeof(newItem.ItemName) || strchr(line, '|') != NULL) {
            printf("[ERROR] Nama terlalu panjang atau terdapat karakter '|'. Coba lagi.\n");
            continue;
        }

        strcpy(newItem.ItemName, line);
        break;
    }

    while (1) {
        printf("\n\n[ENTRY] Ubah Harga item (kosongkan jika tidak mengubah)\nHarga lama: %lld\nHarga baru: ", newItem.Price);
        ReadLine(line, sizeof(line));

        if (line[0] == '\0') {
            newItem.Price = prevItem.Price;
            break;
        }

        if (strlen(line) > 15 || strspn(line, "0123456789") != strlen(line)) {
            printf("\n[ERROR] Harap masukkan HANYA ANGKA di entry ini!\nJangan lebih dari 15 digit!\n");
            continue;
        }

        newItem.Price = atoll(line);
        break;
    }

    while (1) {
        printf("\n\n[ENTRY] Ubah Deskripsi item (kosongkan jika tidak mengubah)\nDeskripsi lama: %s\nDeskripsi baru: ", newItem.Description);
        ReadLine(line, sizeof(line));

        if (strchr(line, '|') != NULL) {
            printf("\n[ERROR] DILARANG MENGGUNAKAN KARAKTER PIPE '|'!!!\n");
            continue;
        }

        if (line[0] == '\0') {
            strcpy(newItem.Description, prevItem.Description);
            break;
        }

        if (strlen(line) >= 200) {
            printf("\n\n[ERROR] Tolong jangan masukkan lebih dari 200 karakter!\n");
            continue;
        }

        strcpy(newItem.Description, line);
        break;
    }

    while (1) {
        printf(
            "\n\n[INFO] DATA LAMA\n > Nama: %s\n > Kelompok: %s\n > Harga: Rp%lld\n > Deskripsi: %s\n",
            prevItem.ItemName,
            Items[prevItem.CategoryID],
            prevItem.Price,
            prevItem.Description
        );

        printf(
            "\n\n[INFO] DATA BARU\n > Nama: %s\n > Kelompok: %s\n > Harga: Rp%lld\n > Deskripsi: %s\n",
            newItem.ItemName,
            Items[newItem.CategoryID],
            newItem.Price,
            newItem.Description
        );

        printf("\n[ENTRY] Terapkan perubahan? (y/else)\n > ");
        ReadLine(line, sizeof(line));
        char c = line[0];

        if (c == 'y' || c == 'Y') {
            int res = UpdateItem(data, id, &newItem);
            if (res == 200) {
                int res2 = WriteData(data, FILE_DATA);
                if (res2 == 200) {
                    printf("\n\n[INFO] Perubahan diterapkan!\n");
                    return;
                } else {
                    HandleResponse(res2);
                    return;
                }
            } else {
                HandleResponse(res);
                return;
            }
        } else {
            printf("\n[INFO] Apakah kamu yakin membatalkan perubahan? (y/else)\n > ");
            ReadLine(line, sizeof(line));
            c = line[0];

            if (c == 'y' || c == 'Y') {
                printf("[INFO] Perubahan dibatalkan oleh user.\n");
                return;
            } else {
                continue;
            }
        }
    }
}

void Delete(Data *data) {
    Show(data);

    char line[256];
    ll id;
    int index;

    printf("\n\n[=== HAPUS DATA ===]\n");

    while (1) {
        printf("\n[ENTRY] Masukkan ID item yang akan dihapus (kosongkan untuk batal)\n > ");
        ReadLine(line, sizeof(line));

        if (line[0] == '\0') {
            printf("\n\n[INFO] Penghapusan item dibatalkan oleh user");
            return;
        }

        id = atoll(line);
        index = FindItem(data, id);

        if (index == -1) {
            printf("\n\n[ERROR] ID %lld tidak ditemukan! coba masukkan lagi!", id);
            continue;
        }

        Item deletedItem = data->Items[index];
        while (1) {
            printf("\n\n[INFO] ITEM TERPILIH");
            printf(
                "\nKelompok: %s\nNama: %s\nHarga: Rp%lld\nDeskripsi: %s",
                Items[deletedItem.CategoryID],
                deletedItem.ItemName,
                deletedItem.Price,
                deletedItem.Description
            );

            printf("\n\n[ENTRY] Hapus item tersebut? (y/else)\n > ");
            ReadLine(line, sizeof(line));

            if (line[0] == 'Y' || line[0] == 'y') {
                printf("\n\nKetik CONFIRM (kapital semua) untuk menghapus\nKalo gajadi kosongkan saja\n > ");
                ReadLine(line, sizeof(line));

                if (line[0] == '\0') {
                    printf("\n\n[INFO] Berhasil membatalkan penghapusan.");
                    continue;
                }

                if (strcmp(line, "CONFIRM") != 0) {
                    printf("\n[ERROR] Harus persis CONFIRM (huruf kapital semua)!\n");
                    continue;
                }

                if (strcmp(line, "CONFIRM") == 0) {
                    int res = DeleteItem(data, id);
                    if (res == 200) {
                        int res2 = WriteData(data, FILE_DATA);
                        if (res2 == 200) {
                            printf("\n\n[INFO] Berhasil menghapus item!");
                            return;
                        } else {
                            HandleResponse(res2);
                            return;
                        }
                    } else {
                        HandleResponse(res);
                        return;
                    }
                }
            } else {
                printf("\n\n[INFO] Penghapusan dibatalkan oleh user.");
                return;
            }
        }
    }
}

int main() {
    static Data data;

    int res = LoadData(&data, FILE_DATA);
    if (res != 200) {
        HandleResponse(res);
        printf("Gagal membaca %s. Jalankan program dari folder proyek.\n", FILE_DATA);
        _getch();
        return 1;
    }

    while (1) {
        int choice = ShowMenu();

        system("cls");

        switch (choice) {
            case 0:
            Add(&data);
            break;

            case 1:
            Update(&data);
            break;

            case 2:
            Delete(&data);
            break;

            case 3:
            Show(&data);
            break;

            case 4:
            printf("\n\n===== Aplikasi ditutup, terima kasihh! =====\n");
            return 0;
        }

        printf("\n\n=== Tekan sembarang tombol untuk kembali ke menu ===\n");
        _getch();
    }
}