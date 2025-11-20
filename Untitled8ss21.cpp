#include <stdio.h>
#include <string.h>
#include <stdlib.h>  
#define MAX_PRODUCTS 100
struct Product {
    char product_id[10];  
    char name[50];        
    float import_price;  
    float selling_price;  
    int quantity;         
};

 
struct Product inventory[MAX_PRODUCTS];
int product_count = 0;

 
double total_revenue = 0.0;

 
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
    printf("\n%-10s | %-30s | %-10s | %-10s | %-10s\n", 
           "Ma SP", "Ten San Pham", "Gia Nhap", "Gia Ban", "So Luong");
    printf("--------------------------------------------------------------------------------------\n");
}
void print_product(const struct Product *p) {
    printf("%-10s | %-30s | %-10.2f | %-10.2f | %-10d\n", 
           p->product_id, p->name, p->import_price, p->selling_price, p->quantity);
}

 
int find_product_index(const char *id) {
    for (int i = 0; i < product_count; i++) {
        if (strcmp(inventory[i].product_id, id) == 0) {
            return i;
        }
    }
    return -1;
}

void initial_input() {
    int num_to_add;
    printf("Nhap so luong san pham muon khoi tao: ");
    if (scanf("%d", &num_to_add) != 1 || num_to_add <= 0) {
        printf("Loi: So luong khong hop le.\n");
        clear_input_buffer();
        return;
    }
    clear_input_buffer(); 

    if (num_to_add > MAX_PRODUCTS) {
        printf("Loi: Vuot qua suc chua toi da (%d san pham).\n", MAX_PRODUCTS);
        return;
    }
    
   
    product_count = 0; 

    for (int i = 0; i < num_to_add; i++) {
        printf("\n--- Nhap thong tin San pham thu %d ---\n", i + 1);
        
        printf("Ma san pham: ");
        fgets(inventory[i].product_id, 10, stdin);
        clean_newline(inventory[i].product_id);

        printf("Ten san pham: ");
        fgets(inventory[i].name, 50, stdin);
        clean_newline(inventory[i].name);

        printf("Gia nhap: ");
        scanf("%f", &inventory[i].import_price);

        printf("Gia ban: ");
        scanf("%f", &inventory[i].selling_price);

        printf("So luong ton kho ban dau: ");
        scanf("%d", &inventory[i].quantity);
        clear_input_buffer();

        
        total_revenue -= (double)inventory[i].quantity * inventory[i].import_price;
    }
    product_count = num_to_add;
    printf("\nDa khoi tao thanh cong %d san pham.\n", num_to_add);
}
void display_products() {
    if (product_count == 0) {
        printf("\nKho hang hien dang trong.\n");
        return;
    }

    printf("\n--- DANH SACH SAN PHAM HIEN CO (%d san pham) ---\n", product_count);
    print_header();
    for (int i = 0; i < product_count; i++) {
        print_product(&inventory[i]);
    }
    printf("--------------------------------------------------------------------------------------\n");
}

void receive_product() {
    char id_to_receive[10];
    int quantity_received;
    
    printf("Nhap Ma san pham can nhap them (nhap Ma moi de them moi): ");
    fgets(id_to_receive, 10, stdin);
    clean_newline(id_to_receive);

    int index = find_product_index(id_to_receive);

    printf("Nhap So luong can nhap them: ");
    if (scanf("%d", &quantity_received) != 1 || quantity_received <= 0) {
        printf("Loi: So luong nhap vao khong hop le.\n");
        clear_input_buffer();
        return;
    }
    clear_input_buffer();

    if (index != -1) {
         
        inventory[index].quantity += quantity_received;
        printf("\nDa nhap them %d don vi cho san pham \"%s\". So luong moi: %d.\n", 
               quantity_received, inventory[index].name, inventory[index].quantity);
        
        
        total_revenue -= (double)quantity_received * inventory[index].import_price;

    } else {
        
        if (product_count >= MAX_PRODUCTS) {
            printf("Loi: Kho hang da day, khong the them san pham moi.\n");
            return;
        }

        struct Product new_p;
        strcpy(new_p.product_id, id_to_receive);

        printf("Nhap Ten san pham moi: ");
        fgets(new_p.name, 50, stdin);
        clean_newline(new_p.name);

        printf("Nhap Gia nhap: ");
        scanf("%f", &new_p.import_price);
        printf("Nhap Gia ban: ");
        scanf("%f", &new_p.selling_price);
        clear_input_buffer();
        
        new_p.quantity = quantity_received;
        
        inventory[product_count] = new_p;
      
        total_revenue -= (double)new_p.quantity * new_p.import_price;
        
        product_count++;
        printf("\nDa them san pham moi \"%s\" voi so luong %d.\n", new_p.name, new_p.quantity);
    }
}

void update_product() {
    char id_to_update[10];
    printf("Nhap Ma san pham muon cap nhat: ");
    fgets(id_to_update, 10, stdin);
    clean_newline(id_to_update);

    int index = find_product_index(id_to_update);

    if (index != -1) {
        struct Product *p = &inventory[index];
        printf("\n--- Cap nhat san pham (Ma: %s, Ten hien tai: %s) ---\n", p->product_id, p->name);

        printf("Nhap Ten san pham moi: ");
        fgets(p->name, 50, stdin);
        clean_newline(p->name);

        printf("Nhap Gia nhap moi: ");
        scanf("%f", &p->import_price);

        printf("Nhap Gia ban moi: ");
        scanf("%f", &p->selling_price);
        
        printf("Nhap So luong ton kho moi (neu muon thay doi): ");
        scanf("%d", &p->quantity); 
        clear_input_buffer();

        printf("\nDa cap nhat thong tin san pham thanh cong.\n");
    } else {
        printf("Loi: Khong tim thay san pham co Ma: %s.\n", id_to_update);
    }
} 
 
int compare_price_asc(const void *a, const void *b) {
    float price_a = ((struct Product*)a)->selling_price;
    float price_b = ((struct Product*)b)->selling_price;
    if (price_a < price_b) return -1;
    if (price_a > price_b) return 1;
    return 0;
}

 
int compare_price_desc(const void *a, const void *b) {
    float price_a = ((struct Product*)a)->selling_price;
    float price_b = ((struct Product*)b)->selling_price;
    if (price_a > price_b) return -1;
    if (price_a < price_b) return 1;
    return 0;
}

void sort_products() {
    if (product_count == 0) {
        printf("\nKhong co san pham de sap xep.\n");
        return;
    }
    
    int choice;
    printf("Chon kieu sap xep (theo Gia Ban):\n");
    printf("1. Tang dan\n");
    printf("2. Giam dan\n");
    printf("Lua chon cua ban: ");
    if (scanf("%d", &choice) != 1) {
        printf("Loi: Lua chon khong hop le.\n");
        clear_input_buffer();
        return;
    }
    clear_input_buffer();

    if (choice == 1) {
        qsort(inventory, product_count, sizeof(struct Product), compare_price_asc);
        printf("\nDa sap xep san pham thanh cong (Tang dan theo gia ban).\n");
    } else if (choice == 2) {
        qsort(inventory, product_count, sizeof(struct Product), compare_price_desc);
        printf("\nDa sap xep san pham thanh cong (Giam dan theo gia ban).\n");
    } else {
        printf("Loi: Lua chon sap xep khong hop le.\n");
        return;
    }
    display_products();
}
void search_product() {
    if (product_count == 0) {
        printf("\nKhong co san pham de tim kiem.\n");
        return;
    }
    
    char search_name[50];
    printf("Nhap Ten san pham muon tim kiem (hoac mot phan ten): ");
    fgets(search_name, 50, stdin);
    clean_newline(search_name);

    int found_count = 0;
    
    printf("\n--- KET QUA TIM KIEM SAN PHAM THEO TEN \"%s\" ---\n", search_name);
    print_header();

    for (int i = 0; i < product_count; i++) {
         
        if (strstr(inventory[i].name, search_name) != NULL) {
            print_product(&inventory[i]);
            found_count++;
        }
    }
    
    printf("--------------------------------------------------------------------------------------\n");
    if (found_count == 0) {
        printf("Khong tim thay san pham nao co ten hoac chua tu khoa \"%s\".\n", search_name);
    } else {
        printf("Tim thay tong cong %d san pham.\n", found_count);
    }
}
void sell_product() {
    char id_to_sell[10];
    int quantity_to_sell;
    
    printf("Nhap Ma san pham can ban: ");
    fgets(id_to_sell, 10, stdin);
    clean_newline(id_to_sell);

    int index = find_product_index(id_to_sell);

    if (index == -1) {
        printf("Loi: Khong tim thay san pham co Ma: %s.\n", id_to_sell);
        return;
    }

    struct Product *p = &inventory[index];

    printf("Nhap So luong can ban (SP: %s, ton kho: %d): ", p->name, p->quantity);
    if (scanf("%d", &quantity_to_sell) != 1 || quantity_to_sell <= 0) {
        printf("Loi: So luong ban khong hop le.\n");
        clear_input_buffer();
        return;
    }
    clear_input_buffer();

     
    if (p->quantity == 0) {
        printf("Khong the ban: San pham \"%s\" da HET HANG.\n", p->name);
        return;
    }

    
    if (quantity_to_sell > p->quantity) {
        printf("Khong the ban: Chi con %d don vi, KHONG CON DU HANG de ban %d don vi.\n", p->quantity, quantity_to_sell);
        return;
    }

    
    p->quantity -= quantity_to_sell;
    
    
    total_revenue += (double)quantity_to_sell * p->selling_price;

    printf("\nBan thanh cong %d don vi san pham \"%s\".\n", quantity_to_sell, p->name);
    printf("So luong ton kho con lai: %d.\n", p->quantity);
}

void display_revenue() {
    printf("\n========================================\n");
    printf("  DOANH THU HIEN TAI: %.2f\n", total_revenue);
    printf("  (Gia tri nay la tong doanh thu ban hang tru di tong chi phi nhap hang)\n");
    printf("========================================\n");
}

 
void show_menu() {
    printf("\n========================================\n");
    printf("       MENU QUAN LY KHO HANG\n");
    printf("========================================\n");
    printf("1. Nhap so luong va thong tin SP (Khoi tao)\n");
    printf("2. Hien thi danh sach san pham\n");
    printf("3. Nhap san pham (Nhap them hang)\n");
    printf("4. Cap nhat thong tin san pham\n");
    printf("5. Sap xep san pham theo Gia ban\n");
    printf("6. Tim kiem san pham theo Ten\n");
    printf("7. Ban san pham\n");
    printf("8. Doanh thu hien tai\n");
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
                initial_input();
                break;
            case 2:
                display_products();
                break;
            case 3:
                receive_product();
                break;
            case 4:
                update_product();
                break;
            case 5:
                sort_products();
                break;
            case 6:
                search_product();
                break;
            case 7:
                sell_product();
                break;
            case 8:
                display_revenue();
                break;
            case 0:
                printf("\n--- Chuong trinh ket thuc. Cam on! ---\n");
                break;
            default:
                printf("\nLoi: Lua chon khong hop le. Vui long chon lai tu 0 den 8.\n");
                break;
        }
        
    } while (choice != 0);  

    return 0;
}
