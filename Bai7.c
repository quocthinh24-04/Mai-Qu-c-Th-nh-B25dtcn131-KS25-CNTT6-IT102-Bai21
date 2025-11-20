#include <stdio.h>
#include <string.h>

struct Book {
    char id[20];
    char title[100];
    char author[50];
    float price;
    char category[50];
};

void inputBook(struct Book *b) {
    printf("Nhap ma sach: ");
    fgets(b->id, sizeof(b->id), stdin);
    b->id[strcspn(b->id, "\n")] = '\0';

    printf("Nhap ten sach: ");
    fgets(b->title, sizeof(b->title), stdin);
    b->title[strcspn(b->title, "\n")] = '\0';

    printf("Nhap tac gia: ");
    fgets(b->author, sizeof(b->author), stdin);
    b->author[strcspn(b->author, "\n")] = '\0';

    printf("Nhap gia sach: ");
    scanf("%f", &b->price);
    while(getchar()!='\n');

    printf("Nhap the loai: ");
    fgets(b->category, sizeof(b->category), stdin);
    b->category[strcspn(b->category, "\n")] = '\0';
}

void printBook(struct Book b) {
    printf("\nMa sach: %s", b.id);
    printf("\nTen sach: %s", b.title);
    printf("\nTac gia: %s", b.author);
    printf("\nGia: %.2f", b.price);
    printf("\nThe loai: %s\n", b.category);
}

int findIndexByID(struct Book books[], int n, char id[]) {
    for (int i = 0; i < n; i++) {
        if (strcmp(books[i].id, id) == 0) return i;
    }
    return -1;
}

int main() {
    struct Book books[100];
    int n = 0, choice;

    while (1) {
        printf("\n=========== MENU ===========\n");
        printf("1. Nhap so luong va thong tin sach\n");
        printf("2. Hien thi thong tin sach\n");
        printf("3. Them sach vao vi tri\n");
        printf("4. Xoa sach theo ma sach\n");
        printf("5. Cap nhat thong tin sach theo ma sach\n");
        printf("6. Sap xep sach theo gia (tang/giam)\n");
        printf("7. Tim kiem sach theo ten\n");
        printf("8. Thoat\n");
        printf("Lua chon cua ban: ");
        scanf("%d", &choice);
        while(getchar()!='\n');

        if (choice == 1) {
            printf("Nhap so luong sach: ");
            scanf("%d", &n);
            while(getchar()!='\n');

            for (int i = 0; i < n; i++) {
                printf("\n--- Sach thu %d ---\n", i+1);
                inputBook(&books[i]);
            }
        }

        else if (choice == 2) {
            printf("\n=== Danh sach sach ===\n");
            for (int i = 0; i < n; i++) {
                printBook(books[i]);
            }
        }

        else if (choice == 3) {
            int pos;
            printf("Nhap vi tri muon chen (0 - %d): ", n);
            scanf("%d", &pos);
            while(getchar()!='\n');

            if (pos < 0 || pos > n) {
                printf("Vi tri khong hop le!\n");
            } else {
                for (int i = n; i > pos; i--) {
                    books[i] = books[i-1];
                }
                printf("\nNhap thong tin sach moi:\n");
                inputBook(&books[pos]);
                n++;
            }
        }

        else if (choice == 4) {
            char idDel[20];
            printf("Nhap ma sach can xoa: ");
            fgets(idDel, sizeof(idDel), stdin);
            idDel[strcspn(idDel, "\n")] = '\0';

            int index = findIndexByID(books, n, idDel);
            if (index == -1) {
                printf("Khong tim thay ma sach!\n");
            } else {
                for (int i = index; i < n - 1; i++) {
                    books[i] = books[i + 1];
                }
                n--;
                printf("Xoa thanh cong!\n");
            }
        }

        else if (choice == 5) {
            char idUpdate[20];
            printf("Nhap ma sach can cap nhat: ");
            fgets(idUpdate, sizeof(idUpdate), stdin);
            idUpdate[strcspn(idUpdate, "\n")] = '\0';

            int index = findIndexByID(books, n, idUpdate);
            if (index == -1) {
                printf("Khong tim thay sach!\n");
            } else {
                printf("Nhap thong tin moi:\n");
                inputBook(&books[index]);
                printf("Cap nhat thanh cong!\n");
            }
        }

        else if (choice == 6) {
            int type;
            printf("1. Tang dan\n2. Giam dan\nChon: ");
            scanf("%d", &type);
            while(getchar()!='\n');

            for (int i = 0; i < n - 1; i++) {
                for (int j = i + 1; j < n; j++) {
                    if ((type == 1 && books[i].price > books[j].price) ||
                        (type == 2 && books[i].price < books[j].price)) {
                        struct Book temp = books[i];
                        books[i] = books[j];
                        books[j] = temp;
                    }
                }
            }
            printf("Sap xep thanh cong!\n");
        }

        else if (choice == 7) {
            char nameSearch[100];
            printf("Nhap ten sach can tim: ");
            fgets(nameSearch, sizeof(nameSearch), stdin);
            nameSearch[strcspn(nameSearch, "\n")] = '\0';

            int found = 0;
            for (int i = 0; i < n; i++) {
                if (strstr(books[i].title, nameSearch) != NULL) {
                    printBook(books[i]);
                    found = 1;
                }
            }
            if (!found) printf("Khong tim thay sach!\n");
        }

        else if (choice == 8) {
            printf("Thoat chuong trinh...\n");
            break;
        }

        else {
            printf("Lua chon khong hop le!\n");
        }
    }

    return 0;
}

