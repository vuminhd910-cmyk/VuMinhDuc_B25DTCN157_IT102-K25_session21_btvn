#include <stdio.h>
#define MAX_PRODUCTS 5
struct Product {
    char name[50];  
    float price;    
    int quantity;   
};

void clean_newline(char *str) {
    int i = 0;
    while (str[i] != '\n' && str[i] != '\0') {
        i++;
    }
    if (str[i] == '\n') {
        str[i] = '\0';
    }
}

int main() {
    
    struct Product products[MAX_PRODUCTS];
    int i;
    double total_value = 0.0; 
    printf("--- NHAP THONG TIN CHO %d SAN PHAM ---\n", MAX_PRODUCTS);
    for (i = 0; i < MAX_PRODUCTS; i++) {
        printf("\n--- Nhap thong tin cho San pham thu %d ---\n", i + 1);
        printf("Nhap Ten san pham: ");
        fgets(products[i].name, 50, stdin);
        clean_newline(products[i].name);
        printf("Nhap Gia don vi (float): ");
        scanf("%f", &products[i].price);
        printf("Nhap So luong ton kho (int): ");
        scanf("%d", &products[i].quantity);
        while (getchar() != '\n'); 
    }
    
    for (i = 0; i < MAX_PRODUCTS; i++) {
         
        total_value += (double)products[i].price * products[i].quantity;
    }
    printf("\n======================================================\n");
    printf("--- TONG KET KHO HANG ---\n");
     
    printf("\nSTT | Ten San Pham | Gia Don Vi | So Luong | Gia Tri\n");
    printf("------------------------------------------------------\n");
    for (i = 0; i < MAX_PRODUCTS; i++) {
        double item_value = (double)products[i].price * products[i].quantity;
        printf("%-3d | %-12s | %-10.2f | %-8d | %.2f\n", 
               i + 1, 
               products[i].name, 
               products[i].price, 
               products[i].quantity,
               item_value);
    }
    printf("------------------------------------------------------\n");
    printf("** TONG GIA TRI TAT CA SAN PHAM (Total Value): %.2f **\n", total_value);
    printf("======================================================\n");

    return 0;
}
