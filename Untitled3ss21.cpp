#include <stdio.h>
struct Address {
    char street[100];
    char city[50];    
    int zip;          
};

 
struct Person {
    char name[50];    
    int age;          
    struct Address address;  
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
     
    struct Person person1;
    printf("Nhap thong tin ca nhan\n"); 
    printf("Nhap Ten: ");
    fgets(person1.name, 50, stdin);
    clean_newline(person1.name);
  
    printf("Nhap Tuoi: ");
    scanf("%d", &person1.age);

     
    while (getchar() != '\n'); 
    
     
    printf("\n--- NHAP THONG TIN DIA CHI ---\n");
    
    printf("Nhap Ten Duong (Street): ");
    
    fgets(person1.address.street, 100, stdin);
    clean_newline(person1.address.street);
    printf("Nhap Ten Thanh Pho (City): ");
    fgets(person1.address.city, 50, stdin);
    clean_newline(person1.address.city);
    printf("Nhap Ma Buu Dien (Zip): ");
    scanf("%d", &person1.address.zip);
    printf("\n===================================\n");
    printf("--- THONG TIN PERSON1 DA NHAP ---\n");
    printf("Ten: %s\n", person1.name);
    printf("Tuoi: %d\n", person1.age);
    printf("\n-- DIA CHI (Address) --\n");
    printf("Duong: %s\n", person1.address.street);
    printf("Thanh Pho: %s\n", person1.address.city);
    printf("Ma Buu Dien (ZIP): %d\n", person1.address.zip);
    printf("===================================\n");

    return 0;
} 
