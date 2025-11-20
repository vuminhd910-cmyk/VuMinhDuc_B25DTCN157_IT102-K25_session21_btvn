#include <stdio.h>
#include <string.h>
#define MAX_BOOKS 3
  

 
struct Book {
    char title[100]; 
    char author[50];  
    float price;     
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
     
    struct Book books[MAX_BOOKS];
    int i;
    printf("--- NHAP THONG TIN CHO %d CUON SACH ---\n", MAX_BOOKS);
    for (i = 0; i < MAX_BOOKS; i++) {
        printf("\n--- Nhap thong tin cho Cuon sach thu %d ---\n", i + 1);
        printf("Nhap Ten sach: ");
        fgets(books[i].title, 100, stdin);
        clean_newline(books[i].title);
        printf("Nhap Ten tac gia: ");
        fgets(books[i].author, 50, stdin);
        clean_newline(books[i].author);
        printf("Nhap Gia cuon sach: ");
        scanf("%f", &books[i].price);
        while (getchar() != '\n'); 
    }
    printf("\n======================================================\n");
    printf("--- THONG TIN TAT CA %d CUON SACH DA NHAP ---\n", MAX_BOOKS);
    printf("STT | Ten Sach (Title) | Tac Gia (Author) | Gia (Price)\n");
    printf("------------------------------------------------------\n");

    for (i = 0; i < MAX_BOOKS; i++) {
        printf("%-3d | %-16s | %-16s | %.2f\n", 
               i + 1, 
               books[i].title, 
               books[i].author, 
               books[i].price);
    }
    printf("======================================================\n");

    return 0;
}
