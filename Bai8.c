#include <stdio.h>
#include <string.h>

struct Product {
    char id[20];
    char name[100];
    float importPrice;
    float sellPrice;
    int quantity;
};

void inputProduct(struct Product *p) {
    printf("Nhap ma san pham: ");
    fgets(p->id, sizeof(p->id), stdin);
    p->id[strcspn(p->id, "\n")] = '\0';

    printf("Nhap ten san pham: ");
    fgets(p->name, sizeof(p->name), stdin);
    p->name[strcspn(p->name, "\n")] = '\0';

    printf("Gia nhap: ");
    scanf("%f", &p->importPrice);

    printf("Gia ban: ");
    scanf("%f", &p->sellPrice);

    printf("So luong: ");
    scanf("%d", &p->quantity);

    while (getchar() != '\n');
}

int findByID(struct Product arr[], int n, char id[]) {
    for (int i = 0; i < n; i++) {
        if (strcmp(arr[i].id, id) == 0)
            return i;
    }
    return -1;
}

void printProduct(struct Product p) {
    printf("\nMa SP: %s", p.id);
    printf("\nTen SP: %s", p.name);
    printf("\nGia nhap: %.2f", p.importPrice);
    printf("\nGia ban: %.2f", p.sellPrice);
    printf("\nSo luong: %d\n", p.quantity);
}

int main() {
    struct Product products[100];
    int n = 0, choice;
    float revenue = 0;

    while (1) {
        printf("\n================ MENU ================\n");
        printf("1. Nhap so luong va thong tin san pham\n");
        printf("2. Hien thi danh sach san pham\n");
        printf("3. Nhap san pham (them vao kho)\n");
        printf("4. Cap nhat thong tin san pham\n");
        printf("5. Sap xep san pham theo gia\n");
        printf("6. Tim kiem san pham theo ten\n");
        printf("7. Ban san pham\n");
        printf("8. Doanh thu hien tai\n");
        printf("9. Thoat\n");
        printf("Lua chon cua ban: ");
        scanf("%d", &choice);
        while (getchar() != '\n');

        if (choice == 1) {
            printf("Nhap so luong san pham: ");
            scanf("%d", &n);
            while (getchar() != '\n');

            for (int i = 0; i < n; i++) {
                printf("\n--- San pham thu %d ---\n", i + 1);
                inputProduct(&products[i]);
                revenue -= products[i].quantity * products[i].importPrice;
            }
        }

        else if (choice == 2) {
            printf("\n=== DANH SACH SAN PHAM ===\n");
            for (int i = 0; i < n; i++) {
                printProduct(products[i]);
            }
        }

        else if (choice == 3) {
            char id[20];
            printf("Nhap ma san pham can nhap kho: ");
            fgets(id, sizeof(id), stdin);
            id[strcspn(id, "\n")] = '\0';

            int pos = findByID(products, n, id);
            int amount;

            if (pos != -1) {
                printf("San pham da ton tai!\n");
                printf("Nhap so luong muon nhap: ");
                scanf("%d", &amount);
                while (getchar() != '\n');

                products[pos].quantity += amount;
                revenue -= amount * products[pos].importPrice;
                printf("Nhap them thanh cong!\n");
            }
            else {
                printf("San pham moi! Nhap thong tin:\n");
                inputProduct(&products[n]);
                revenue -= products[n].quantity * products[n].importPrice;
                n++;
            }
        }

        else if (choice == 4) {
            char id[20];
            printf("Nhap ma san pham can cap nhat: ");
            fgets(id, sizeof(id), stdin);
            id[strcspn(id, "\n")] = '\0';

            int pos = findByID(products, n, id);

            if (pos == -1) {
                printf("Khong tim thay san pham!\n");
            } else {
                printf("Nhap thong tin moi:\n");
                inputProduct(&products[pos]);
            }
        }

        else if (choice == 5) {
            int type;
            printf("1. Tang dan\n2. Giam dan\nChon: ");
            scanf("%d", &type);
            while (getchar() != '\n');

            for (int i = 0; i < n - 1; i++) {
                for (int j = i + 1; j < n; j++) {
                    if ((type == 1 && products[i].sellPrice > products[j].sellPrice) ||
                        (type == 2 && products[i].sellPrice < products[j].sellPrice)) {
                        struct Product tmp = products[i];
                        products[i] = products[j];
                        products[j] = tmp;
                    }
                }
            }
            printf("Sap xep thanh cong!\n");
        }

        else if (choice == 6) {
            char key[100];
            printf("Nhap ten san pham can tim: ");
            fgets(key, sizeof(key), stdin);
            key[strcspn(key, "\n")] = '\0';

            int found = 0;
            for (int i = 0; i < n; i++) {
                if (strstr(products[i].name, key)) {
                    printProduct(products[i]);
                    found = 1;
                }
            }

            if (!found) printf("Khong tim thay!\n");
        }

        else if (choice == 7) {
            char id[20];
            printf("Nhap ma san pham can ban: ");
            fgets(id, sizeof(id), stdin);
            id[strcspn(id, "\n")] = '\0';

            int pos = findByID(products, n, id);

            if (pos == -1) {
                printf("Khong tim thay san pham!\n");
            }
            else if (products[pos].quantity == 0) {
                printf("Het hang!\n");
            }
            else {
                int amount;
                printf("Nhap so luong muon ban: ");
                scanf("%d", &amount);
                while (getchar() != '\n');

                if (amount > products[pos].quantity) {
                    printf("Khong con du hang!\n");
                } else {
                    products[pos].quantity -= amount;
                    revenue += amount * products[pos].sellPrice;
                    printf("Ban thanh cong!\n");
                }
            }
        }

        else if (choice == 8) {
            printf("\nDoanh thu hien tai: %.2f\n", revenue);
        }

        else if (choice == 9) {
            printf("Thoat chuong trinh...\n");
            break;
        }

        else {
            printf("Lua chon khong hop le!\n");
        }
    }

    return 0;
}

