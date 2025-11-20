#include <stdio.h>
#include <string.h>  
struct Car {
    char model[50]; 
    int year;       
    float price;    
};

int main() {
     
    struct Car myCar;
    strcpy(myCar.model, "BMW G7");
    myCar.year = 2024;
    myCar.price = 45000.50;  
    printf("---Thong tin xe cua toi (myCar)---\n");
    printf("Mau xe (Model): %s\n", myCar.model);
    printf("Nam san xuat (Year): %d\n", myCar.year);
    printf("Gia (Price): %.2f\n", myCar.price);

    return 0;
}
