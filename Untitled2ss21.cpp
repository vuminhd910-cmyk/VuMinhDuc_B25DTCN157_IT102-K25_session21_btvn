#include <stdio.h>
struct Student {
    char name[50];   
    int age;        
    float grade;     
};

int main() {
    struct Student student1;
    printf("--- NHAP THONG TIN HOC SINH ---\n");
    printf("Nhap ten hoc sinh: ");
    fgets(student1.name, 50, stdin);
    size_t len = 0;
    while (student1.name[len] != '\n' && student1.name[len] != '\0') {
        len++;
    }
    if (student1.name[len] == '\n') {
        student1.name[len] = '\0';
    }

    printf("Nhap tuoi hoc sinh: ");
    scanf("%d", &student1.age);
    printf("Nhap diem trung binh (GPA): ");
    scanf("%f", &student1.grade);
    printf("\nTHONG TIN HOC SINH DA NHAP\n");
    printf("Ten: %s\n", student1.name);
    printf("Tuoi: %d\n", student1.age);
    printf("Diem trung binh (GPA): %.2f\n", student1.grade);  

    return 0;
}
 
