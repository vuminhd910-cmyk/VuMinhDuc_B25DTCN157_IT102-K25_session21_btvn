#include <stdio.h>
#include <string.h>
#include <stdlib.h> 
#define MAX_BOOKS 100 
struct Book {
    char book_id[10];  
    char title[100];  
    char author[50];    
    float price;       
    char genre[30];        
};

struct Book library[MAX_BOOKS];
int book_count = 0;
void clean_newline(char *str) {
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}
 
void clear_input_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

 
void print_header() {
    printf("\n%-10s | %-40s | %-20s | %-10s | %-15s\n", 
           "Ma Sach", "Ten Sach", "Tac Gia", "Gia Tien", "The Loai");
}

 
void print_book(const struct Book *book) {
    printf("%-10s | %-40s | %-20s | %-10.2f | %-15s\n", 
           book->book_id, book->title, book->author, book->price, book->genre);
}

 
void input_books() {
    int num_to_add, i;
    printf("Nhap so luong sach muon them vao: ");
    if (scanf("%d", &num_to_add) != 1 || num_to_add <= 0) {
        printf("Loi: So luong khong hop le.\n");
        clear_input_buffer();
        return;
    }
    clear_input_buffer(); 

    if (book_count + num_to_add > MAX_BOOKS) {
        printf("Loi: Vuot qua suc chua toi da (%d sach).\n", MAX_BOOKS);
        return;
    }

    for (i = 0; i < num_to_add; i++) {
        printf("\n--- Nhap thong tin sach thu %d ---\n", book_count + i + 1);
        
        printf("Ma sach (toi da 9 ky tu): ");
        fgets(library[book_count + i].book_id, 10, stdin);
        clean_newline(library[book_count + i].book_id);

        printf("Ten sach (Title): ");
        fgets(library[book_count + i].title, 100, stdin);
        clean_newline(library[book_count + i].title);

        printf("Tac gia (Author): ");
        fgets(library[book_count + i].author, 50, stdin);
        clean_newline(library[book_count + i].author);

        printf("Gia tien (Price): ");
        if (scanf("%f", &library[book_count + i].price) != 1) {
            printf("Loi: Gia tien khong hop le. Dat mac dinh la 0.\n");
            library[book_count + i].price = 0;
        }
        clear_input_buffer();

        printf("The loai (Genre): ");
        fgets(library[book_count + i].genre, 30, stdin);
        clean_newline(library[book_count + i].genre);
    }
    book_count += num_to_add;
    printf("\nDa them thanh cong %d cuon sach.\n", num_to_add);
}

 
void display_books() {
    if (book_count == 0) {
        printf("\nThu vien hien dang trong. Vui long them sach truoc.\n");
        return;
    }

    printf("\n--- DANH SACH CAC CUON SACH HIEN CO (%d cuon) ---\n", book_count);
    print_header();
    for (int i = 0; i < book_count; i++) {
        print_book(&library[i]);
    }
    printf("----------------------------------------------------------------------------------------------------\n");
}

 
void insert_book() {
    if (book_count >= MAX_BOOKS) {
        printf("Loi: Thu vien da day, khong the them sach moi.\n");
        return;
    }

    int position;
    printf("Nhap vi tri muon them sach (tu 1 den %d): ", book_count + 1);
    if (scanf("%d", &position) != 1 || position < 1 || position > book_count + 1) {
        printf("Loi: Vi tri khong hop le.\n");
        clear_input_buffer();
        return;
    }
    clear_input_buffer();

      
    int index = position - 1;

     
    for (int i = book_count; i > index; i--) {
        library[i] = library[i - 1];
    }
    
     
    printf("\n--- Nhap thong tin sach moi tai vi tri %d ---\n", position);

    printf("Ma sach (toi da 9 ky tu): ");
    fgets(library[index].book_id, 10, stdin);
    clean_newline(library[index].book_id);

    printf("Ten sach (Title): ");
    fgets(library[index].title, 100, stdin);
    clean_newline(library[index].title);

    printf("Tac gia (Author): ");
    fgets(library[index].author, 50, stdin);
    clean_newline(library[index].author);

    printf("Gia tien (Price): ");
    if (scanf("%f", &library[index].price) != 1) {
        printf("Loi: Gia tien khong hop le. Dat mac dinh la 0.\n");
        library[index].price = 0;
    }
    clear_input_buffer();

    printf("The loai (Genre): ");
    fgets(library[index].genre, 30, stdin);
    clean_newline(library[index].genre);

    book_count++;
    printf("\nDa them sach \"%s\" vao vi tri %d thanh cong.\n", library[index].title, position);
}

 
void delete_book() {
    if (book_count == 0) {
        printf("\nKhong co sach de xoa.\n");
        return;
    }

    char id_to_delete[10];
    printf("Nhap Ma sach muon xoa: ");
    fgets(id_to_delete, 10, stdin);
    clean_newline(id_to_delete);

    int found_index = -1;
    for (int i = 0; i < book_count; i++) {
         
        if (strcmp(library[i].book_id, id_to_delete) == 0) {
            found_index = i;
            break;
        }
    }

    if (found_index != -1) {
        printf("Da xoa sach \"%s\" (Ma: %s) thanh cong.\n", library[found_index].title, id_to_delete);
        
         
        for (int i = found_index; i < book_count - 1; i++) {
            library[i] = library[i + 1];
        }
        book_count--;
    } else {
        printf("Loi: Khong tim thay sach co Ma sach: %s.\n", id_to_delete);
    }
}

 
void update_book() {
    if (book_count == 0) {
        printf("\nKhong co sach de cap nhat.\n");
        return;
    }
    
    char id_to_update[10];
    printf("Nhap Ma sach muon cap nhat: ");
    fgets(id_to_update, 10, stdin);
    clean_newline(id_to_update);

    int found_index = -1;
    for (int i = 0; i < book_count; i++) {
        if (strcmp(library[i].book_id, id_to_update) == 0) {
            found_index = i;
            break;
        }
    }

    if (found_index != -1) {
        struct Book *book = &library[found_index];
        printf("\n--- Cap nhat thong tin sach (Ma: %s, Ten hien tai: %s) ---\n", book->book_id, book->title);

        printf("Nhap Ten sach moi: ");
        fgets(book->title, 100, stdin);
        clean_newline(book->title);

        printf("Nhap Tac gia moi: ");
        fgets(book->author, 50, stdin);
        clean_newline(book->author);

        printf("Nhap Gia tien moi: ");
        if (scanf("%f", &book->price) != 1) {
            printf("Loi: Gia tien khong hop le. Giu nguyen gia cu.\n");
        }
        clear_input_buffer();

        printf("Nhap The loai moi: ");
        fgets(book->genre, 30, stdin);
        clean_newline(book->genre);

        printf("\nDa cap nhat thong tin sach thanh cong.\n");
    } else {
        printf("Loi: Khong tim thay sach co Ma sach: %s.\n", id_to_update);
    }
}

 
int compare_prices_asc(const void *a, const void *b) {
    float price_a = ((struct Book*)a)->price;
    float price_b = ((struct Book*)b)->price;
    if (price_a < price_b) return -1;
    if (price_a > price_b) return 1;
    return 0;
}

 
int compare_prices_desc(const void *a, const void *b) {
    float price_a = ((struct Book*)a)->price;
    float price_b = ((struct Book*)b)->price;
    if (price_a > price_b) return -1;
    if (price_a < price_b) return 1;
    return 0;
}

 
void sort_books() {
    if (book_count == 0) {
        printf("\nKhong co sach de sap xep.\n");
        return;
    }
    
    int choice;
    printf("Chon kieu sap xep:\n");
    printf("1. Tang dan theo gia\n");
    printf("2. Giam dan theo gia\n");
    printf("Lua chon cua ban: ");
    if (scanf("%d", &choice) != 1) {
        printf("Loi: Lua chon khong hop le.\n");
        clear_input_buffer();
        return;
    }
    clear_input_buffer();

    if (choice == 1) {
         
        qsort(library, book_count, sizeof(struct Book), compare_prices_asc);
        printf("\nDa sap xep sach thanh cong (Tang dan theo gia).\n");
    } else if (choice == 2) {
        qsort(library, book_count, sizeof(struct Book), compare_prices_desc);
        printf("\nDa sap xep sach thanh cong (Giam dan theo gia).\n");
    } else {
        printf("Loi: Lua chon sap xep khong hop le.\n");
        return;
    }
    display_books();
}

 
void search_book_by_title() {
    if (book_count == 0) {
        printf("\nKhong co sach de tim kiem.\n");
        return;
    }
    
    char search_title[100];
    printf("Nhap Ten sach muon tim kiem: ");
    fgets(search_title, 100, stdin);
    clean_newline(search_title);

    int found_count = 0;
    
    printf("\n--- KET QUA TIM KIEM SACH THEO TEN \"%s\" ---\n", search_title);
    print_header();

    for (int i = 0; i < book_count; i++) {
         
        if (strstr(library[i].title, search_title) != NULL) {
            print_book(&library[i]);
            found_count++;
        }
    }
    
    printf("----------------------------------------------------------------------------------------------------\n");
    if (found_count == 0) {
        printf("Khong tim thay cuon sach nao co ten hoac chua tu khoa \"%s\".\n", search_title);
    } else {
        printf("Tim thay tong cong %d cuon sach.\n", found_count);
    }
}

   
void show_menu() {
    printf("\n========================================\n");
    printf("          MENU QUAN LY THU VIEN\n");
    printf("========================================\n");
    printf("1. Nhap so luong va thong tin sach\n");
    printf("2. Hien thi thong tin tat ca sach\n");
    printf("3. Them sach vao vi tri\n");
    printf("4. Xoa sach theo Ma sach\n");
    printf("5. Cap nhat thong tin sach theo Ma sach\n");
    printf("6. Sap xep sach theo Gia\n");
    printf("7. Tim kiem sach theo Ten sach\n");
    printf("0. Thoat chuong trinh\n");
    printf("----------------------------------------\n");
    printf("Lua chon cua ban: ");
}

 
int main() {
    int choice;
    
    do {
        show_menu();
        
        if (scanf("%d", &choice) != 1) {
            choice = -1; 
            clear_input_buffer();
        } else {
            clear_input_buffer(); 
        }

        switch (choice) {
            case 1:
                input_books();
                break;
            case 2:
                display_books();
                break;
            case 3:
                insert_book();
                break;
            case 4:
                delete_book();
                break;
            case 5:
                update_book();
                break;
            case 6:
                sort_books();
                break;
            case 7:
                search_book_by_title();
                break;
            case 0:
                printf("\n--- Chuong trinh ket thuc. Tam biet! ---\n");
                break;
            default:
                printf("\nLoi: Lua chon khong hop le. Vui long chon lai tu 0 den 7.\n");
                break;
        }
        
    } while (choice != 0);  

    return 0;
}
